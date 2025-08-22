/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-22 08:29:05
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-22 08:40:55
 * @FilePath: \TCPIP\12\select.c
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#include<stdio.h>
#include<unistd.h>
#include<sys/time.h>
#include<sys/select.h>
#define BUF_SIZE 30

/*  
    FD_ZERO(fd_set *fdest);
    FD_SET(int fd, fd_set *fdset);
    FD_CLR(int fd, fd_set *fdset);
    FD_ISSET(int fd, fd_set *fdset);

    struct timeval
    {
        long tv_sec;
        long tv_usec;
    }
*/

int main(int argc, char *argv[]) {
    fd_set reads, temps;
    int result, str_len;
    char buf[BUF_SIZE];
    struct timeval timeout;
    FD_ZERO(&reads);
    FD_SET(0, &reads);

    /*
        timeout.tv_sec=5;
        timeout.tv_uec=0;
    */

   while (1)
   {
        temps=reads;
        timeout.tv_sec=5;
        timeout.tv_usec=0;
        result=select(1, &temps, 0, 0, &timeout);
        if(result==-1) {
            puts("select() error");
            break;
        }else if(result ==0) {
            puts("Time-out!");
        }else {
            if(FD_ISSET(0, &temp)) {
                str_len=read(0, buf, BUF_SIZE);
                buf[str_len]=0;
                printf("message from console: %s", buf);
            }
        }
   }
   
}