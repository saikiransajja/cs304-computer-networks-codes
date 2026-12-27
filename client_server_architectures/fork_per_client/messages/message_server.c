#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <strings.h>

int main(int argc, char **argv){
    int status, sfd, nsfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    pid_t pid;

    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);

    status=bind(sfd, (struct sockaddr*) &servaddr, sizeof(servaddr));
    if(status<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    status=listen(sfd, 13);
    if(status<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while(1){
        clilen=sizeof(cliaddr);
        nsfd=accept(sfd, (struct sockaddr*) &cliaddr, &clilen);
        if(nsfd<0){
            perror("accept");
            exit(EXIT_FAILURE);
        }
        if((pid=fork())==0){
            close(sfd);

            char ip[INET_ADDRSTRLEN];
            if(inet_ntop(AF_INET, (struct sockaddr*)&cliaddr, ip, sizeof(ip))==NULL){
                perror("inet_ntop");
                exit(EXIT_FAILURE);
            }
            printf("Connected to %s : %d\n", ip, ntohs(cliaddr.sin_addr.s_addr));

            char input[256];
            read(nsfd, input, sizeof(input));
            printf("Received from client : %s", input);
            close(nsfd);
            exit(0);
        }
        close(nsfd);
    }
}