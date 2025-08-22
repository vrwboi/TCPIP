/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-19 08:34:44
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-19 09:53:42
 * @FilePath: \TCPIP\5\housework\demo5_server.c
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
    struct sockaddr_in serv_adr, clnt_adr;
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

    clnt_adr_sz = sizeof(clnt_adr);
    clnt_sock = accept(serv_sock, (struct sockaddr*)&serv_adr, &clnt_adr_sz );
    if(clnt_sock == -1)
        error_handling("accept() ");

    char *client_msg = NULL;
    if(recv_string(clnt_sock, &client_msg) == 0) {
        printf("Received from client: %s \n", client_msg);
    }else {
        error_handling("cant recv_string from client");
    }

    const char * server_msg = "Hello Clinet I'm server";
    if(send_string(clnt_sock, server_msg) != 0)
        error_handling("send_string() server_msg");

    free(client_msg);

    char *client_msg2 = NULL;
    if(recv_string(clnt_sock, &client_msg2) == 0) {
        printf("Received from client2: %s \n", client_msg2);
    }else {
        error_handling("cant recv_string from client");
    }    

    close(clnt_sock);
    close(serv_sock);
    return 0;

}
