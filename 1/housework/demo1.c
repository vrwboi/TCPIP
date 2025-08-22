#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>
#define BUF_MAXSIZE 100

void error_handling(const char *message) {
    perror(message);
    exit(1);
}


int main(int argc, char *argv[]) {
    int fd_src, fd_dest;
    ssize_t num_read;
    char buffer[BUF_MAXSIZE];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <dest_file>\n", argv[0]);
        exit(1);
    }

    fd_src = open(argv[1], O_RDONLY);
    if(fd_src == -1) 
        error_handling("can't open source file ,error !");

    fd_dest = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd_dest == 1) {
        close(fd_src);
    }

    while((num_read = read(fd_src, buffer, BUF_MAXSIZE)) > 0) {
        ssize_t  nwritten = 0, total_written = 0;
        printf("get size num_read: %ld", num_read);
        while(total_written < num_read) {
            nwritten = write(fd_dest, buffer + total_written, num_read - total_written);
            if(nwritten == -1) {
                close(fd_dest);
                close(fd_src);
                exit(1);
            }
            total_written += nwritten;
        }
    }

        if (num_read == -1) {
        close(fd_src);
        close(fd_dest);
        error_handling("read error");
    }

    close(fd_src);
    close(fd_dest);

    printf("File copied successfully (low-level I/O).\n");

    return 0;
}