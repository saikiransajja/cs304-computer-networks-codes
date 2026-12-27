#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/shm.h>
#include <signal.h>

struct memory{
    char buff[100];
    pid_t pid1, pid2;
};

struct memory* shmptr;

int status=1;

void handler(int signo){
    if(signo==SIGUSR1){
        status=1;
    }
    return;
}



int main(int argc, char** argv){
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);

    shmptr = (struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid1=pid;

    signal(SIGUSR1, handler);

    //Wait if another client is connected
    if(status==0){
        pause();
    }

    int sfd, ret;
    struct sockaddr_in servaddr;

    //SOCKET.....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //INITIALIZING THE IP AND PORT ADDRESSES....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECTING TO THE SERVER....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected Successfully...\n");

    //SERVICE REDIRECTION STARTS....
    char service[10];
    printf("Type your service : %s", service);
    scanf("%s", service);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE RELATED DATA TRANSFER
    int arr[5]={7, 6, 34, 2, 9};
    char sbuff[100];
    for(int i=0; i<5; i++){
        char nums[20];
        sprintf(nums, "%d\n", arr[i]);
        strcat(sbuff, nums);
    }
    printf("Message sent to the server:\n%s", sbuff);
    send(sfd, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER
    char rbuff[100];
    recv(sfd, rbuff, sizeof(rbuff), 0);
    printf("Server : %s", rbuff);

    kill(shmptr->pid2, SIGUSR1);
    pause();

    return 0;
}