#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <strings.h>

int main(int argc, char** argv){
    int status;
    int sfd;
    struct sockaddr_in servaddr;

    if(argc!=2){
        exit(EXIT_FAILURE);
    }

    //socket()
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd==-1){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //initializing server address to connect
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    status=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    if(status==0){
        perror("invalid format");
        exit(EXIT_FAILURE);
    }
    else if(status==-1){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }
    printf("Type a message : ");
    //connecting to the server
    status=connect(sfd, (struct sockaddr*) &servaddr, sizeof(servaddr));
    if(status<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    char input[256];
    read(STDIN_FILENO, input, sizeof(input));
    // send()
    write(sfd, input, strlen(input)+1);
}