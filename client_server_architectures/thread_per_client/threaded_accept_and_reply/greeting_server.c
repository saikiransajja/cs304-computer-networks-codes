#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

struct sock_fd{
	int sfd;
	int nsfd;
};

//int sfd, nsfd;
int connected=0;

void* serve(void* args){
	while(1){
		struct sockaddr_in cliaddr;
		socklen_t clilen = sizeof(cliaddr);
		int sfd=*(int*)args;
		printf("Going to accept....\n");
		int nsfd = accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
		if(nsfd<0){
			exit(EXIT_FAILURE);
		}
		char ip[INET_ADDRSTRLEN];
		if(inet_ntop(AF_INET, &cliaddr.sin_addr, ip, sizeof(ip))==NULL){
		    perror("inet_ntop");
		    exit(EXIT_FAILURE);
		}
		printf("Connection accepted from %s : %d\n", ip, ntohs(cliaddr.sin_port));
		printf("Clients connected = %d\n", ++connected);
		send(nsfd, "Hey there, welcome to my server", sizeof("Hey there, welcome to my server"), 0);
		//pthread_exit((void*)(intptr_t)nsfd);
	}
	return NULL;
}

int main(int argc, char** argv){
    struct sockaddr_in servaddr, cliaddr;
    int sfd, nsfd, ret;
    pid_t pid;

    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initializing the addresses
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9000);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);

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

   	pthread_t thread;
    if(pthread_create(&thread, NULL, &serve, &sfd)==-1){
    	perror("pthread_create");
    	exit(EXIT_FAILURE);
    }
    //void* ret;
    pthread_join(thread, NULL);
    //nsfd=(int)(intptr_t)ret;
    //send(nsfd, "Hey there, welcome to my server", sizeof("Hey there, welcome to my server"), 0);
}
