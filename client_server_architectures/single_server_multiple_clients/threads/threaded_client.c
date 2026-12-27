#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

void* receive(void* args){
    int sfd=*(int *)args;
    char buff[256];
    recv(sfd, buff, sizeof(buff), 0);
    printf("Server : %s", buff);
    return NULL;
}

int main(int argc, char** argv){
    int sfd, ret;
    struct sockaddr_in servaddr;

    //SOCKET...
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initializing the address
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    ret=inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //Connecting to the server
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    //Receiving message
    pthread_t thread;
    if(pthread_create(&thread, NULL, &receive, &sfd)==-1){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread, NULL);
    return 0;
}