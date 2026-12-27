#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int port(char* portno){
	int sum=0;
	for(int i=0; i<strlen(portno); i++){
		sum = sum*10 + (portno[i] - '0');
	}
	return sum;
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

    //Initializing the server address
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(port(argv[2]));
    servaddr.sin_addr.s_addr=inet_addr(argv[1]);

    //CONNECT...
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected Successfully...\n");

    //SERVICE REDIRECTION STARTS....
    char service[10];
    printf("Type your service : ");
    scanf("%s", service);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE RELATED DATA TRANSFER
    char sbuff[100];
    printf("Enter the number : ");
    scanf("%s", sbuff);
    printf("Message sent to the server: %s\n", sbuff);
    send(sfd, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER
    char rbuff[100];
    int k=recv(sfd, rbuff, sizeof(rbuff), 0);
    //printf("No of bytes : %d\n", k);
    rbuff[k]='\0';
    printf("Server : %s", rbuff);
    return 0;
}
