#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(){
    int sfd, ret;
    struct sockaddr_in servaddr;

    //Socket....
    sfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initialization of server address....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4239);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
    // servaddr.sin_addr.s_addr=htonl(INADDR_ANY);

    //Sending message to server....
    char sendd[]="Hi";
    ret=sendto(sfd, sendd, strlen(sendd)+1, 0, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    //Receiving message from server....
    char rec[100];
    socklen_t servlen=sizeof(servaddr);
    ret=recvfrom(sfd, rec, sizeof(rec), 0, (struct sockaddr*)&servaddr, &servlen);
    printf("Server : %s", rec);
    return 0;
}