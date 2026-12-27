#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

struct socket_fd{
    int sfd;
    int nsfd;
};

void* serve(void* args){
    struct socket_fd* sockfds=(struct socket_fd*) args;
    // close(sockfds->sfd);
    send(sockfds->nsfd, "Hey Client!! Welcome to my server", sizeof("Hey Client!! Welcome to my server"), 0);
    return NULL;
}

int main(int argc, char** argv){
    struct sockaddr_in servaddr, cliaddr;
    int sfd, nsfd, ret, connected=0;
    pthread_t thread;

    //Socket...
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initializing the address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    // servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
    ret=inet_pton(AF_INET, "127.0.0.1", &cliaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //BINDING...
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    printf("Binded successfully....\n");
    sleep(1);

    //LISTENING...
    ret=listen(sfd, 10);
    if(ret<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Listening Successfully....\n");
    
    while(1){
        //accept clients....
        socklen_t clilen=sizeof(cliaddr);
        nsfd=accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
        if(nsfd<0){
            perror("accept");
            exit(EXIT_FAILURE);
        }

        char ip_addr[INET_ADDRSTRLEN];
        if(inet_ntop(AF_INET, &cliaddr.sin_addr, ip_addr, sizeof(ip_addr))==NULL){
            perror("inet_ntop");
            exit(EXIT_FAILURE);
        }
        printf("Connected accepted from client - %s : %d\n", ip_addr, htons(cliaddr.sin_port));
        printf("Clients connected : %d\n", ++connected);
        //making thread
        struct socket_fd sockfds;
        sockfds.nsfd=nsfd;
        sockfds.sfd=sfd;
        if(pthread_create(&thread, NULL, &serve, &sockfds)==-1){
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
        pthread_join(thread, NULL);
    }
}