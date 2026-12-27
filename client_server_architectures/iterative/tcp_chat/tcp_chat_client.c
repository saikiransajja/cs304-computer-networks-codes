#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main(){
    int sfd, status;
    struct sockaddr_in servaddr;
    char buff[1024], input[1024];
    socklen_t clilen;

    //initializing the socket
    if((sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP))<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //initializing the address of the port and IP
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    if(inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr)<=0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //connect...
    if((status=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr)))<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    //sending a message...
    printf("Enter a message : ");
    fgets(buff, sizeof(buff), stdin);
    send(sfd, buff, strlen(buff), 0);
    printf("Message sent to server...\n");

    //receiving a message...
    read(sfd, input, sizeof(input));
    printf("Message from server : %s", input);

    // close(sfd);
    return 0;
}