#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <unistd.h>

int connected=0;

void* serve(void* args){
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
    //send(nsfd, "Hey there, welcome to my server", sizeof("Hey there, welcome to my server"), 0);
	pthread_exit((void*)(intptr_t)nsfd);
}

int main(){
    int sfd, nsfd, ret;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen=sizeof(cliaddr);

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
    
    //Setting port and address reusability
    int optval = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //BIND....
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    printf("Binding....\n");
    // sleep(1);

    //LISTEN....
    ret=listen(sfd, 5);
    if(ret<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Listening....\n");

    printf("Printf compiling required services....\n");
    system("gcc square_service.c -o s1");
    //system("gcc service2.c -o s2");
    //system("gcc service3.c -o s3");
    // sleep(1);
    printf("Services compiled successfully...\n");

    char* args[]={"", NULL};
    while(1){
        pthread_t thread;
    	if(pthread_create(&thread, NULL, &serve, &sfd)==-1){
    		perror("pthread_create");
    		exit(EXIT_FAILURE);
    	}
    	void* ret;
    	pthread_join(thread, &ret);
    	nsfd=(int)(intptr_t)ret;
        int c=0;
        c=fork();
        if(c>0){
            close(nsfd);
            // wait(NULL);
        }
        else if(c==0){
            printf("Accepted....\n");
            close(sfd);
            dup2(nsfd, 1);
            dup2(nsfd, 0);
            char service[20];
            int k=recv(nsfd, service, sizeof(service), 0);
            service[k]='\0';
            args[0]=service;
            execvp(args[0], args);
        }
    }
}
