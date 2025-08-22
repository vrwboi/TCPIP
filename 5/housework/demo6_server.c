/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-19 08:34:44
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-19 11:08:29
 * @FilePath: \TCPIP\5\housework\demo6_server.c
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>   
#include<sys/socket.h>
#include"demo5_tool.h"


#define BUF_SIZE 1024

void error_handling(char *message) {
    fputs("message", stderr);
    fputc('\n', stderr);
    exit(1);
}   


int main(int argc, char *argv[]) {
    int serv_sock , clnt_sock;
    char message[BUF_SIZE];
    struct sockaddr_in serv_adr, clnt_addr;
    socklen_t clnt_adr_sz;

    if(argc != 2) {
        printf("Usage: %s <port> \n", argv[0]);
        exit(1);
    }

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(serv_sock == -1) 
        error_handling("sock() error");
    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(atoi(argv[1]));

    if(bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr)) == -1)
        error_handling("bind() error");

    if(listen(serv_sock, 5) == -1)
        error_handling("listen() error");
    socklen_t clnt_len = sizeof(clnt_addr);
    clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_len);
    char *filename = NULL;
    if(recv_string(clnt_sock, &filename) < 0) {
        fprintf(stderr, "Failed to receve file name\n");
        close(clnt_sock);
    }
    printf("Client requested file: %s\n", filename);

    FILE *fp = fopen(filename, "rb");
    if(!fp) {
        printf("File not found, closing connection\n");
        free(filename);
        close(clnt_sock);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if(filesize > 0x7FFFFFFF) {
        fprintf(stderr, "File to large\n");
        fclose(fp);
        free(filename);
        close(clnt_sock);
    }

    uint32_t fsize = htonl((uint32_t)filesize);
            if(write_all(clnt_sock, &fsize, 4) != 4) {
            fprintf(stderr, "Send file size failed\n");
            fclose(fp);
            free(filename);
            close(clnt_sock);
        }

        // 4. 发送文件内容
        char buf[1024];
        size_t read_bytes;
        while((read_bytes = fread(buf, 1, sizeof(buf), fp)) > 0) {
            if(write_all(clnt_sock, buf, read_bytes) != (ssize_t)read_bytes) {
                fprintf(stderr, "Send file content failed\n");
            fclose(fp);
            free(filename);
            close(clnt_sock);   
            close(serv_sock);
            }
        }
        printf("File transfer done\n");

        fclose(fp);
        free(filename);
        close(clnt_sock);

    
    close(serv_sock);
    return 0;

}
