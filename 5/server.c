#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>


#define BUF_SIZE 1024
#define OPSZ 4
void error_handling(char *message) {
    fputs("message", stderr);
    fputc('\n', stderr);
    exit(1);
}   

int calculate(int opnum, int opnds[], char op) {
    int result = opnds[0] ,i = 0;
    switch (op)
    {
    case '+':
        for(int i = 0; i < opnum; i++){
            printf("get opnds:%d number: %d \n",i, opnds[i]);
            result += opnds[i];
        }
        break;
     case '-':
        for(int i = 1; i < opnum; i++)
            result -= opnds[i];
        break;
    case '*':
        for(int i = 1; i < opnum; i++)
            result -= opnds[i];
        break;
    
    default:
        break;
    }

    return result;
}


int main(int argc, char *argv[]) {
    int serv_sock , clnt_sock;
    char message[BUF_SIZE];
    int str_len, i;
    int result,recv_cnt, open_cnt, recv_len;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;

    if(argc != 2) {
        printf("Usage: %s <port> \n", argv[0]);
        exit(1);
    }

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(serv_sock == -1) 
        error_handling("sock() error");
    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(atoi(argv[1]));

    if(bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr)) == -1)
        error_handling("bind() error");

    if(listen(serv_sock, 5) == -1)
        error_handling("listen() error");

    clnt_adr_sz = sizeof(clnt_adr);

    for(i = 0; i < 5; i++) {
        open_cnt = 0;
        clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_adr, &clnt_adr_sz);
        if(clnt_sock == -1)
            error_handling("accept() error");
        else 
            printf("Connected Client %d\n", i+1);

        read(clnt_sock, &open_cnt, 1);//char
        printf("get num%d \n", open_cnt);
        recv_len = 0;
        while ((open_cnt*OPSZ + 1) > recv_len)
        {
            recv_cnt = read(clnt_sock, &message[recv_len], BUF_SIZE-1);
            //printf("get read%d", (int)message[recv_len]);
            recv_len += recv_cnt;
        }
        printf("get %c \n",message[recv_len-1]);
        result=calculate(open_cnt, (int*)message, message[recv_len-1]);
        write(clnt_sock, (char*)&result, sizeof(result));
        close(clnt_sock);
    }

    close(serv_sock);
    return 0;

}
