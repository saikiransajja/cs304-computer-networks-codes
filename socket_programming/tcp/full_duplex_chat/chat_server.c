#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>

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
    int sfd, nsfd, status;
    struct sockaddr_in servaddr, cliaddr;
    char* msg="Hello from server";
    char buff[1024], input[1024];
    int clilen=sizeof(cliaddr);
    pthread_t thread1, thread2;

    //initializing the socket ....
    if((sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP))<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //forcefull utilization of port..
    int opt=1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR|SO_REUSEPORT, &opt, sizeof(opt));

    //initializing the server addresses of port and IP
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);

    //bind ....
    if(bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr))<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    //listen....
    if(listen(sfd, 13)<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }

    //accept....
    if((nsfd=accept(sfd, (struct sockaddr*)&cliaddr, (socklen_t*)&clilen))<0){
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // //receive message....
    // int k=read(nsfd, buff, sizeof(buff));
    // if(k>0){
    //     printf("Data received from client : %s", buff);
    // }

    //send message....
    // printf("Enter a message : ");
    // fgets(input, sizeof(input), stdin);
    // send(nsfd, input, strlen(input)+1, 0);
    // printf("Sent message to client   : %s", input);
    // close(nsfd);

    status=pthread_create(&thread1, NULL, &recvmsgs, &nsfd);
    if(status<0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    status=pthread_create(&thread1, NULL, &sendmsgs, &nsfd);
    if(status<0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}