#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main(int argc, char** argv){
    struct sockaddr_in servaddr, cliaddr;
    int sfd, nsfd, ret, connected=0;
    pid_t pid;

    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Port Reuse
    int optval = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Initializing the addresses
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4239);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
    // if(inet_pton(AF_INET, "172.20.188.178", &servaddr.sin_addr)==0){
    //     perror("inet_pton");
    //     exit(EXIT_FAILURE);
    // }

    //BINDING...
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    printf("Binded Successfully...\n");

    //LISTENING....
    ret=listen(sfd, 10); //listening to 10 clients (at max)
    if(ret<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Listening successfully...\n");

    while(1){
        //accepting clients....
        socklen_t clilen=sizeof(cliaddr);
        nsfd=accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
        if(nsfd<0){
            perror("accept");
            exit(EXIT_FAILURE);
        }

        //getting the client address in the form of string format
        //inet_ntoa(cliaddr.sin_addr) -> gets the address in string form
        //inet_ntop(AF_INET, &cliaddr.sin_addr, ip, sizeof(ip)) -> gets the address in string form
        //ntohs(cliaddr.sin_port) -> gives a short number of the IP port
        char ip[INET_ADDRSTRLEN];
        if(inet_ntop(AF_INET, &cliaddr.sin_addr, ip, sizeof(ip))==NULL){
            perror("inet_ntop");
            exit(EXIT_FAILURE);
        }
        printf("Connection accepted from %s : %d\n", ip, ntohs(cliaddr.sin_port));
        printf("Clients connected = %d\n", ++connected);

        //creating child for sending client messages
        if((pid=fork())==0){
            close(sfd);//close the sfd
            send(nsfd, "Hey there, welcome to my server", sizeof("Hey there, welcome to my server"), 0);
        }
    }
}