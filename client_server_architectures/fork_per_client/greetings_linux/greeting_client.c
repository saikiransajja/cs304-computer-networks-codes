#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int port(char* portno){
	int sum=0;
	for(int i=0; i<strlen(portno); i++){
		sum = sum*10 + (portno[i] - '0');
	}
	return sum;
}

int main(int argc, char** argv){ //./client 127.0.0.1 9000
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

    //Recieving message
    char buff[256];
    recv(sfd, buff, sizeof(buff), 0);
    printf("Server : %s\n", buff);
    return 0;
}
