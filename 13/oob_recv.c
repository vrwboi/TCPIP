#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/time.h>
#include<sys/select.h>
#include<signal.h>

/*
    sszie_t send(int sockfd, const void *buf, size_t nbytes, int flags);
    ssize_t recv(int sockfd, void *buf, size_t nbytes, int flags);

    MSG_OOB  用于传输带外数据 Out-of-band data
    MSG_PEEK 验证输入缓冲中是否存在接收的数据
    MSG_DONTROUTE 数据传输过程中不参照路由标，
                    在本地网络中寻找目的地
    MSG_DONTWAIT 调用I/O函数时不阻塞，用于使用非阻塞I/O
    MSG_WAITALL 防止函数返回， 直到接收全部请求的字节数
*/

#define BUF_SIZE 30
void error_handling(char *message) {
    fputs(message, stderr);
    fputc('\n' ,stderr);
    exit (1) ;
}

void urg_handler(int signo);

int acpt_sock;
int recv_sock;

int main(int argc, char *argv[]) 
{
    struct sockaddr_in recv_adr, serv_adr;
    int str_len, state;
    socklen_t serv_adr_sz;
    struct sigaction act;
    char buf[BUF_SIZE];
    if(argc!=2) {
        printf("Usage:%s <port>\n", argv[0]);
        exit(1);
    }

    act.sa_handler=urg_handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags=0;

    acpt_sock=socket(PF_INET, SOCK_STREAM, 0);
    memset(&recv_adr, 0, sizeof(recv_adr));
    recv_adr.sin_family=AF_INET;
    recv_adr.sin_addr.s_addr=htonl(INADDR_ANY);
    recv_adr.sin_port=htons(atoi(argv[1]));

    if(bind(acpt_sock, (struct sockaddr*)&recv_adr, sizeof(recv_adr))==-1)
        error_handling("bind() error");
    listen(acpt_sock, 5);

    serv_adr_sz=sizeof(serv_adr);
    recv_sock=accept(acpt_sock, (struct sockaddr*)&serv_adr, &serv_adr_sz);

    fcntl(recv_sock, F_SETOWN, getpid());
    state=sigaction(SIGURG, &act, 0);

    while ((str_len=recv(recv_sock, buf, sizeof(buf), 0))!=0)
    {
        if(str_len==-1)
            continue;
        buf[str_len]=0;
        puts(buf);
    }
    close(recv_sock);
    close(acpt_sock);
    return 0;
}

void urg_handler(int signo)
{
    int str_len;
    char buf[BUF_SIZE];
    str_len=recv(recv_sock, buf, sizeof(buf)-1, MSG_OOB);
    buf[str_len]=0;
    printf("Urgent message: %s \n", buf);
}