#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>

int main(){
    int sfd, nsfd, ret;
    // int sfd[3];
    char *serverIP = "127.0.0.1";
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
    servaddr.sin_port=htons(9877);
    servaddr.sin_addr.s_addr=inet_addr(serverIP);

    //BIND....
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    printf("Binding....\n");
    // sleep(1);

    //LISSTEN....
    ret=listen(sfd, 5);
    if(ret<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Listening....\n");

    printf("Printf compiling required services....\n");
    system("gcc square_service.c -o s1");
    system("gcc minimum_service.c -o s2");
    system("gcc maximum_service.c -o s3");
    // sleep(1);
    printf("Services compiled successfully...\n");

    char* args[]={"", NULL};
    while(1){
        nsfd=accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
        printf("Accepted Client!");
        if(nsfd<0){
            perror("accept");
            exit(EXIT_FAILURE);
        }
        int c=0;
        c=fork();
        if(c>0){
            close(nsfd);
            // wait(NULL);
        }
        else if(c==0){
            printf("Accepted....\n");
            close(sfd);
            dup2(nsfd, 1);
            dup2(nsfd, 0);
            char service[20];
            int k=recv(nsfd, service, sizeof(service), 0);
            service[k]='\0';
            args[0]=service;
            execvp(args[0], args);
        }
    }
}