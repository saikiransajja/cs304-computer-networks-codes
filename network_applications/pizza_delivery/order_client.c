#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv){
    int sfd, ret, port;
    struct sockaddr_in servaddr;

    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //ADDRESS INITIALIZATION OF IP AND PORT
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4000);
    ret=inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECT TO THE SERVER....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");

    //SERVICE REDIRECTION....
    printf("Enter the order that you want : ");
    char service[200];
    fgets(service, sizeof(service), stdin);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE REDIRECTION....
    printf("Enter the order that you want : ");
    // scanf("%s", service);
    fgets(service, sizeof(service), stdin);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE PROVIDED BY THE SERVER....
    char rbuff[100]="";
    recv(sfd, rbuff, sizeof(rbuff), 0);
    printf("Delivery : %s", rbuff);
    return 0;
}