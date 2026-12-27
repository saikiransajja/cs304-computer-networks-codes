#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv){
    int clsfd, sfd, ret;
    struct sockaddr_in servaddr, coservaddr;
    socklen_t servlen=sizeof(servaddr);

    //Socket....
    clsfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(clsfd<0||sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initialization of connection less server address....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4238);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
    //Initialization of connection oriented server address....
    bzero(&coservaddr, sizeof(coservaddr));
    coservaddr.sin_family=AF_INET;
    coservaddr.sin_port=htons(atoi(argv[1]));
    coservaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    //Sending message to connection less server....
    char message[50];
    sprintf(message, "%s %s %s", argv[1], argv[2], argv[3]); //"port servicename serviceno" 
    sendto(clsfd, message, strlen(message)+1, 0, (struct sockaddr*)&servaddr, sizeof(servaddr));
    //Receiving status from connection less server....
    bzero(message, sizeof(message));
    recvfrom(clsfd, message, sizeof(message), 0, (struct sockaddr*)&servaddr, &servlen);
    printf("Message : %s\n", message);
    
    //Connect to connection oriented server.....
    ret=connect(sfd, (struct sockaddr*)&coservaddr, sizeof(coservaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    //Receiving message from server....
    bzero(message, sizeof(message));
    ret=recv(sfd, message, sizeof(message), 0);
    printf("Server : %s", message);
    return 0;
}