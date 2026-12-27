#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

int main(int argc, char** argv){// ./client 4000 127.0.0.1
    int sfd, ret;
    struct sockaddr_in servaddr;

    //Socket....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Address initialization....
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(atoi(argv[1]));
    servaddr.sin_addr.s_addr=inet_addr(argv[2]);

    //Connect....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected succesfully....\n");

    //Message from server....
    char msg[20];
    recv(sfd, msg, sizeof(msg), 0);
    printf("Server : %s\n", msg);

    //Send message to service....
    bzero(msg, sizeof(msg));
    strcpy(msg, "I Need your Service");
    send(sfd, msg, strlen(msg)+1, 0);
    return 0;
}