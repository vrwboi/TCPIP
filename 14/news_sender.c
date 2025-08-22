/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-22 11:31:47
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-22 11:52:54
 * @FilePath: \TCPIP\14\news_sender.c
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


#define TLL 64
#define BUF_SIZE 30
void error_handling(char *message) {
    fputs("message", stderr);
    fputc('\n', stderr);
    exit(1);
}   


int main(int argc, char *argv[]) 
{
    int send_sock;
    struct sockaddr_in mul_adr;
    int time_live=TLL;
    FILE *fp;
    char buf[BUF_SIZE];
    if(argc!=3) {
        printf("Usage: %s <GroupIp> <PORT> \n", argv[0]);
        exit(1);
    }

    send_sock=socket(PF_INET, SOCK_DGRAM, 0);
    memset(&mul_adr, 0, sizeof(mul_adr));
    mul_adr.sin_family=AF_INET;
    mul_adr.sin_addr.s_addr=inet_addr(argv[1]); 
    mul_adr.sin_port=htons(atoi(argv[2]));

    // setsockopt(send_sock, IPPROTO_IP, 
    //             IP_MULTICAST_TTL, (void*)&time_live, sizeof(time_live));
    if (setsockopt(send_sock, IPPROTO_IP, 
                 IP_MULTICAST_TTL, (void*)&time_live, sizeof(time_live)) < 0) {
        perror("setsockopt() IP_ADD_MEMBERSHIP error");
        exit(1);
    }

    if((fp=fopen("new.txt", "r"))==NULL)
        error_handling("fopen() error");

    while (!feof(fp))
    {
        fgets(buf ,BUF_SIZE ,fp);
        sendto(send_sock, buf, strlen(buf),
                0, (struct sockaddr*)&mul_adr, sizeof(mul_adr));
        sleep(2);
    }
    fclose(fp);
    close(send_sock);
    return 0;
}