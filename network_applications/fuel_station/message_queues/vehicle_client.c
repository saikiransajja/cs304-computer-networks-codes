#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <pthread.h>
#include <signal.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <poll.h>
#include <sys/select.h>
#include <errno.h>
#include <fcntl.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
#include <net/ethernet.h>
// #include <netinet/ether.h>

#include <time.h>

void* receive(void* args){
    int sfd=*(int *)args;
    while(1){
        char buff[100];
        int k=recv(sfd, buff, sizeof(buff), 0);
        buff[k]='\0';
        printf("\rReceived : %s\n", buff);
    }
}

void* sender(void* args){
    int sfd=*(int *)args;
    while(1){
        char buff[100];
        printf("\rEnter : ");
        scanf("%s", buff);
        int k=send(sfd, buff, strlen(buff)+1, 0);
    }
}

int main(int argc, char **argv){
    int sfd, ret;
    struct sockaddr_in servaddr;
    ssize_t clilen=sizeof(servaddr);

    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    servaddr.sin_family=AF_INET;
    if(strcmp(argv[1], "petrol")==0){
        servaddr.sin_port=htons(9000);
    } else if(strcmp(argv[1], "diesel")==0){
        servaddr.sin_port=htons(9001);
    } else if(strcmp(argv[1], "gas")==0){
        servaddr.sin_port=htons(9002);
    }
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    char data[100];
    
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("connected successfully\n");

    pthread_t sender_thread, receiver_thread;

    if(pthread_create(&receiver_thread, NULL, &receive, &sfd)==-1){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    if(pthread_create(&sender_thread, NULL, &sender, &sfd)==-1){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(receiver_thread, NULL);
    pthread_join(sender_thread, NULL);

    // printf("Enter something....\n");
    // scanf("%s", data);



    // send(sfd, data, strlen(data)+1, 0);

    // char buff[100];
    // int k=recv(sfd, buff, sizeof(buff), 0);
    // buff[k]='\0';
    // printf("The data received is : %s", data);
    return 0;
}