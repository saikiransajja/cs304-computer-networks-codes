#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main(int argc, char** argv){
    int sfd, ret;
    struct sockaddr_in servaddr;

    //SOCKET...
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initializing the server address
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4239);

    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    // ret=inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
    if(ret==0){
        perror("Invalid format");
        exit(EXIT_FAILURE);
    }

    //CONNECT...
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    //Recieving message
    char buff[256];
    recv(sfd, buff, sizeof(buff), 0);
    printf("Server : %s", buff);
    return 0;
}