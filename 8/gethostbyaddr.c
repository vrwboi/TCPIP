/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-20 11:30:32
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-20 11:31:45
 * @FilePath: \TCPIP\8\gethostbyaddr.c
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
#include<netdb.h>


#define BUF_SIZE 30
void error_handling(char *message) {
    fputs("message", stderr);
    fputc('\n', stderr);
    exit(1);
}   


int main(int argc, char *argv[])
{
    int i;
    struct hostent *host;
    struct sockaddr_in addr;
    if(argc!=2) {
        printf("Usage: %s <IP> \n", argv[0]);
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_addr.s_addr=inet_addr(argv[1]);
    host=gethostbyaddr((char*)&addr.sin_addr,4,AF_INET);
    if(!host)
        error_handling("gethost... error");
    
    for(i=0; host->h_aliases[i]; i++)
        printf("Aliases %d %s \n", i+1, host->h_aliases[i]);

    for(i=0; host->h_addr_list[i]; i++)
        printf("IP addr %d: %s \n",i+1, 
                inet_ntoa(*(struct in_addr*)host->h_addr_list[i]));
} 