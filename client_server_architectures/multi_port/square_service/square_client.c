#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv){//./client 127.0.0.1 9000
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
    sscanf(argv[2],"%d", &port);
    servaddr.sin_port=htons(port);
    servaddr.sin_addr.s_addr=inet_addr(argv[1]);

    //CONNECT TO THE SERVER....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");

   	//SERVICE REDIRECTION STARTS....
    char service[10];
    printf("Type your service : ");
    scanf("%s", service);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE RELATED DATA TRANSFER
    char sbuff[100];
    printf("Enter the number : ");
    scanf("%s", sbuff);
    printf("Message sent to the server: %s\n", sbuff);
    send(sfd, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER
    char rbuff[100];
    int k=recv(sfd, rbuff, sizeof(rbuff), 0);
    //printf("No of bytes : %d\n", k);
    rbuff[k]='\0';
    printf("Server : %s", rbuff);
    return 0;
}
