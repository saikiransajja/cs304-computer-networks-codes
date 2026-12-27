#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <signal.h>
#include <sys/shm.h>

struct memory{
    char buff[100];
    pid_t pid1, pid2;
};

struct memory* shmptr;

int status=0;

void handler(int signo){
    status=1;
    return;
}

int main(int argc, char** argv){
    //Shared Memory Data....
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr=(struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid1=pid;

    //Signal...
    signal(SIGUSR1, &handler);

    //Socket Data....
    int sfd1, ret, port, sfd2;
    struct sockaddr_in servaddr;

    //SOCKET....
    sfd1=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd1<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //ADDRESS INITIALIZATION OF IP AND PORT
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    sscanf(argv[2],"%d", &port);
    servaddr.sin_port=htons(port);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECT TO THE SERVER....
    ret=connect(sfd1, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");

    //SERVICE REDIRECTION....
    printf("Enter the service that you want : ");
    char service[20];
    scanf("%s", service);
    // send(sfd1, service, strlen(service)+1, 0);

    //Notify...
    kill(shmptr->pid2, SIGUSR1);
    pause();
    sleep(2);
    //Connect to Observer....
    //SOCKET....
    sfd2=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd2<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //ADDRESS INITIALIZATION OF IP AND PORT
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    sscanf(argv[2],"%d", &port);
    servaddr.sin_port=htons(port+1000);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECT TO THE SERVER....
    ret=connect(sfd2, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");

    //Send the service...
    send(sfd2, service, strlen(service)+1, 0);
    printf("Sent the Service...\n");

    //SERVICE INPUT....
    int arr[5]={1, 2, 3, 4, 5};
    char sbuff[100]="";
    for(int i=0; i<5; i++){
        char nums[20];
        sprintf(nums, "%d\n", arr[i]);
        strcat(sbuff, nums);
    }
    printf("Data sent to service :\n%s", sbuff);
    send(sfd2, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER....
    char rbuff[100]="";
    recv(sfd2, rbuff, sizeof(rbuff), 0);
    printf("Server : %s", rbuff);
    return 0;
}