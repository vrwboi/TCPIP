/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-20 11:58:17
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-20 15:08:51
 * @FilePath: \TCPIP\9\sock_type.c
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>

void error_handling(char *message) {
    fputs("message", stderr);
    fputc('\n', stderr);
    exit(1);
}   

int main(int argc, char *argv[]) 
{
    int tcp_sock, udp_sock;
    int sock_type;
    socklen_t optlen;
    int state;

    optlen = sizeof(sock_type);
    tcp_sock = socket(PF_INET,SOCK_STREAM,0);
    udp_sock = socket(PF_INET,SOCK_DGRAM,0);
    printf("SOCK_STREAM: %d \n", SOCK_STREAM);
    printf("SOCK_STRAM: %d \n", SOCK_DGRAM);

    state=getsockopt(tcp_sock, SOL_SOCKET, SO_TYPE, (void*)&sock_type, &optlen);
    if(state)
        error_handling("getsockopt() error!");
    printf("Socket type one: %d \n", sock_type);

    state=getsockopt(udp_sock, SOL_SOCKET, SO_TYPE, (void*)&sock_type, &optlen);
    if(state)
        error_handling("getsockopt() error!");
    printf("Socket type one: %d \n", sock_type);
}