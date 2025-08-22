/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-15 17:06:37
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-15 17:16:42
 * @FilePath: \TCPIP\3\main.c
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

/*
    //端口号 uint16_t 
    //IP地址 uint32_t
    struct sockaddr_in
    {
        sa_family_t sin_family;
        uint16_t sin_port;
        struct in_addr sin_addr;
        char sin_zero[8];
    }

    struct sockaddr
    {
        sa_family_t sin_family;
        char sa_data[14];
    }

    struct in_addr
    {
        In_addr_t s_addr;
    }
*/
/*
int main(int argc, char *argv[]) {
    unsigned short host_port = 0x1234;
    unsigned short net_port;
    unsigned long host_addr = 0x12345678;
    unsigned long net_addr;

    net_port = htons(host_port);//小端
    net_addr = htonl(host_addr);//小端

    printf("Host ordered port: %#x \n", host_port);
    printf("Network ordered port: %#X \n", net_port);
    printf("Host ordered address: %#lx \n", host_addr);
    printf("Network ordered address: %#lx \n", net_addr);
}
*/


int main(int argc, char *argv[]) {
    char *addr1 = "1.2.3.4";
    char *addr2 = "1,2,3,256";

    unsigned long conv_addr = inet_addr(addr1);
    if(conv_addr == INADDR_NONE)
        printf("Error occured! \n");
    else
        printf("Network ordered interger addr: %#lx \n", conv_addr);

    conv_addr = inet_addr(addr2);
    if(conv_addr == INADDR_NONE)
        printf("Error occured! \n");
    else
        printf("Network ordered interger addr: %#lx \n", conv_addr);

    char *addr = "127.232.124.79";
    struct sockaddr_in addr_inet;

    if(!inet_aton(addr, &addr_inet.sin_addr))
        printf("Conversion error");
    else 
        printf("Network ordered integer addr: %#x \n",
                addr_inet.sin_addr.s_addr);

}