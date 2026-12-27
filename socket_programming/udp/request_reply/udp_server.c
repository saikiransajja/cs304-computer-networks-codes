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
    int sfd, ret;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen=sizeof(cliaddr);

    //Socket....
    sfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Address Initialization....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4239);
    // servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
    servaddr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);

    //Setting port and address reusability
    int optval = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Bind....
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    //Receive from the client....
    char buff[100] = {0};
    ret=recvfrom(sfd, buff, sizeof(buff) - 1, 0, (struct sockaddr*)&cliaddr, &clilen);
    if(ret<0){
        perror("recvfrom");
        exit(EXIT_FAILURE);
    }
    printf("Client : %s\n", buff);
    
    //Send to client....
    printf("Sending message to client....\n");
    strcpy(buff, "Hey There");
    ret=sendto(sfd, buff, strlen(buff) + 1, 0, (struct sockaddr*)&cliaddr, clilen);
    if(ret<0){
        perror("sendto");
        exit(EXIT_FAILURE);
    }
    return 0;
}