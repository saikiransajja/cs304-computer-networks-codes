#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

void* sendmsgs(void *args){
    int sfd=*(int*)args;
    char buff[1024];
    while(1){
        bzero(buff, sizeof(buff));
        printf("Enter a message : ");
        fgets(buff, sizeof(buff), stdin);
        send(sfd, buff, strlen(buff)+1, 0);
        if(strcmp(buff, "exit\n")==0)
            exit(1);
        // printf("Message sent to server...\n");
    }
    return NULL;
}

void* recvmsgs(void *args){
    int sfd=*(int *)args;
    char input[100];
    while(1){
        bzero(input, sizeof(input));
        read(sfd, input, sizeof(input));
        if(strcmp(input, "exit\n")==0){
            printf("Exitting...\n");
            exit(1);
        }
        printf("\rMessage from server : %s", input);
    }
    return NULL;
}

int main(){
    int sfd, status;
    struct sockaddr_in servaddr;
    char buff[1024], input[1024];
    socklen_t clilen;
    pthread_t thread1, thread2;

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
    // printf("Enter a message : ");
    // fgets(buff, sizeof(buff), stdin);
    // send(sfd, buff, strlen(buff), 0);
    // printf("Message sent to server...\n");


    //receiving a message...
    // read(sfd, input, sizeof(input));
    // printf("Message from server : %s", input);

    status=pthread_create(&thread1, NULL, &sendmsgs, &sfd);
    if(status<0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    status=pthread_create(&thread1, NULL, &recvmsgs, &sfd);
    if(status<0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    // close(sfd);
    return 0;
}