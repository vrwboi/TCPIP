/*
 * @Author: vrwboi && virwboi
 * @Date: 2025-08-19 09:05:09
 * @LastEditors: vrwboi && virwboi
 * @LastEditTime: 2025-08-19 10:10:01
 * @FilePath: \TCPIP\5\housework\demo5_tool.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#include<unistd.h>
#include<arpa/inet.h>
#include<string.h>
#include<stdlib.h>
#include<stdio.h>

ssize_t write_all(int fd, const void *buf, size_t count) {
    size_t bytes_written = 0;
    const char *p = buf;
    while(bytes_written < count) {
        ssize_t n = write(fd, p + bytes_written, count - bytes_written);
        if(n <= 0) return -1;
        bytes_written += n;
    }
    return bytes_written;
}


ssize_t read_all(int fd, void *buf, size_t count) {
    size_t bytes_read = 0;
    char *p = buf;
    while(bytes_read < count) {
        ssize_t n = read(fd, p + bytes_read, count-bytes_read);
        if(n <=0) return -1;
        bytes_read+=n;
    }
    return bytes_read;
}

int send_string(int sock, const char *str) {
    uint32_t len = strlen(str);
    uint32_t n_str = htonl(len);

    if(write(sock, &n_str, sizeof(n_str)) != sizeof(n_str))
        return -1;
    
    if(write(sock, str, len) != (ssize_t)len)
        return -1;

    return 0;
}


int recv_string(int sock, char **out_str) {
    uint32_t nlen_net;
    if(read_all(sock, &nlen_net, sizeof(nlen_net)) != sizeof(nlen_net)) {
        perror("read length");
        return -1;
    }

    uint32_t nlen_host = ntohl(nlen_net);
    char *buf = malloc(nlen_host+1);
    if(!buf) return -1;

    if(read_all(sock, buf, nlen_host) != (ssize_t)nlen_host) {
        free(buf);
        perror("read string");
        return -1;
    }
    buf[nlen_host] = '\0';
    *out_str = buf;
    return 0;
}