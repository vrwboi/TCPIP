/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-21 08:31:39
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-21 08:38:53
 * @FilePath: \TCPIP\9\echo_mpclient.c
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
#include<sys/wait.h>
#include<signal.h>
#include<netdb.h>

#define BUF_SIZE 30
void error_handling(char *message) {
    fputs(message, stderr);
    fputc('\n' ,stderr);
    exit (1) ;
}

void read_contine(int sock, char *buf) {
    while (1)
    {
        int str_len=read(sock, buf, BUF_SIZE);
        if(str_len == 0) {
            return ;
        }
        buf[str_len] = 0;
        printf("Message from server: %s", buf);
    }
    
}

void write_coutine(int sock, char *buf) {
    while (1)
    {
        fgets(buf, BUF_SIZE, stdin);
        if(!strcmp(buf, "q\n") || !strcmp(buf, "Q\n")) {
            shutdown(sock, SHUT_WR);
            return;
        }
        write(sock, buf, strlen(buf));
    }
    
}


int main(int argc ,char *argv[]) {
    int sock;
    pid_t pid;
    char buf[BUF_SIZE];
    struct sockaddr_in serv_adr;
    if(argc != 3) {
        printf("Usage: %s <IP> <port> \n", argv[0]);
        exit(1);
    }

    sock=socket(PF_INET, SOCK_STREAM, 0);
    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family=AF_INET;
    serv_adr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_adr.sin_port=htons(atoi(argv[2]));

    if(connect(sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr))==-1)
        error_handling("connect() error!");

    pid=fork();
    if(pid==0) 
        write_coutine(sock, buf);
    else
        read_contine(sock, buf);

    close(sock);
    return 0;
}   