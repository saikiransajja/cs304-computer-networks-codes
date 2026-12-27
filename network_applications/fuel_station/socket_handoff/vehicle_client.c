#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
#include <net/ethernet.h>
#include <poll.h>
#include <sys/select.h>
#include <sys/un.h>
#include <netinet/udp.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <signal.h>
#include <fcntl.h>

void* thread_func(void* args){
    int sfd=*(int *)args;
    char buff[100];
    int k=recv(sfd, buff, sizeof(buff), 0);
    buff[k]='\0';
    printf("Server : %s\n", buff);
    return NULL;
}

int main(){
    int sfd, val, port=7855;
    struct sockaddr_in servaddr;
    pthread_t receivemsg;
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(port);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    val=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(val<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");
    printf("Enter the fuel that you want : ");
    char fueltype[10];
    scanf("%s", fueltype);
    send(sfd, &fueltype, 1, 0);
    printf("Enter the amount of the fuel : ");
    char fuelamount[10];
    scanf("%s", fuelamount);
    send(sfd, fuelamount, strlen(fuelamount)+1, 0);

    pthread_t recvthread1, recvthread2;
    val=pthread_create(&recvthread1, NULL, &thread_func, &sfd);
    if(val==-1){
        perror("Thread error");
        exit(EXIT_FAILURE);
    }

    val=pthread_create(&recvthread1, NULL, &thread_func, &sfd);
    if(val==-1){
        perror("Thread error");
        exit(EXIT_FAILURE);
    }

    pthread_join(recvthread1, NULL);
    pthread_join(recvthread2, NULL);
    // char rbuff[100];
    // int k=recv(sfd, rbuff, sizeof(rbuff), 0);
    // rbuff[k]='\0';
    // printf("Server : %s\n", rbuff);

    // bzero(rbuff, sizeof(rbuff));
    // k=recv(sfd, rbuff, sizeof(rbuff), 0);
    // rbuff[k]='\0';
    // printf("Server : %s\n", rbuff);

    // bzero(rbuff, sizeof(rbuff));
    // k=recv(sfd, rbuff, sizeof(rbuff), 0);
    // rbuff[k]='\0';
    // printf("Billing Person : %s\n", rbuff);

    return 0;
}