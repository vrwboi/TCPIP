/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-19 10:06:50
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-19 10:46:49
 * @FilePath: \TCPIP\5\housework\demo6_client.c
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
    int sock;
    char filename[BUF_SIZE];
    char buf[BUF_SIZE];
    int result, open_cnt, i;
    struct sockaddr_in serv_adr;
    if(argc != 3) {
        printf("Usag :%s <IP> <port>\n", argv[0]);
        exit(1);
    }

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if(sock == -1)
        error_handling("sock() error");

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = PF_INET;
    serv_adr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_adr.sin_port = htons(atoi(argv[2]));

    if(connect(sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr))== -1)
        error_handling("connect() error");
    else
        puts("Connected ...");

    if(fgets(filename, sizeof(filename),stdin) == NULL) {
        fprintf(stderr, "Failed to read filename\n");
        close(sock);
        return 1;
    }

    filename[strcspn(filename, "\r\n")] = 0;

    if(send_string(sock, filename) != 0) {
        fprintf(stderr, "Send filename failed \n");
        close(sock);
        return 1;
    }

    uint32_t fsize_net;
    ssize_t ret = read_all(sock, &fsize_net, 4);
    if(ret != 4) {
        fprintf(stderr, "File not found or server close connection\n");
        close(sock);
        return 1;
    }
    uint32_t fsize = ntohl(fsize_net);
    printf("File size: %u bytes\n", fsize);

    FILE *fp = fopen(filename, "wb");
    if(!fp) {
        fprintf(stderr, "Cannot open file to write\n");
        close(sock);
        return 1;
    }

    size_t total = 0;
    if(total < fsize) {
        size_t read_len = (fsize - total) > sizeof(buf) ? sizeof(buf) :
                                            (fsize - total);
        ssize_t n = read_all(sock, buf, read_len);
        if(n != (ssize_t)read_len) {
            fprintf(stderr, "File transfer interrupted\n");
            fclose(fp);
            close(sock);
        }

        fwrite(buf, 1, n, fp);
        total+=n;
    }
    printf("File received , total %zu bytes\n", total);
    fclose(fp);
    close(sock);

    return 0;
}