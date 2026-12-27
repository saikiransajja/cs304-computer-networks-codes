#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/un.h>
#include <sys/shm.h>
#include <signal.h>

int main(){
    int sfd, nsfd, ret;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen=sizeof(cliaddr);

    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //INITIALIZE THE IP AND PORT ADDRESSS...
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4000);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);

    //BIND....
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    printf("Binding....\n");
    // sleep(1);

    //LISTEN....
    ret=listen(sfd, 5);
    if(ret<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Listening....\n");

    printf("Printf compiling required services....\n");
    system("gcc square_service.c -o s1");
    system("gcc factorial_service.c -o s2");
    // sleep(1);
    printf("Services compiled successfully...\n");

    char* args[]={"", NULL};
    
    while(1){
        nsfd=accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
        if(nsfd<0){
            exit(EXIT_FAILURE);
        }
        // printf("Accepted Client!");
        int c=0;
        c=fork();
        if(c>0){
            close(nsfd);
            // wait(NULL);
        }
        else if(c==0){
            close(sfd);
            dup2(nsfd, 1);
            dup2(nsfd, 0);
            char service[20];
            int k=recv(nsfd, service, sizeof(service), 0);
            // service[k]='\0';
            args[0]=service;
            execvp(args[0], args);
        }
    }
}