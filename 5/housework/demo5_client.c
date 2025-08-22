/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-19 10:06:50
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-19 10:09:10
 * @FilePath: \TCPIP\5\housework\demo5_client.c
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
    char message[BUF_SIZE];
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

    const char *msg1 = "Hello from client first";
    if (send_string(sock, msg1) != 0)
        error_handling("send_string() msg1");

    // 2. 接收服务器返回字符串
    char *srv_reply = NULL;
    if (recv_string(sock, &srv_reply) == 0) {
        printf("Received from server: %s\n", srv_reply);
        free(srv_reply);
    } else {
        error_handling("recv_string() srv_reply");
    }

    // 3. 再次向服务器发送字符串
    const char *msg2 = "Hello from client second";
    if (send_string(sock, msg2) != 0)
        error_handling("send_string() msg2");

    close(sock);
    return 0;
    return 0;
}