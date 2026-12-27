#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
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

int main(){
    //Shared Memory Data....
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr=(struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid2=pid;

    //Signal...
    signal(SIGUSR1, handler);
    // pause();

    int count=3, connected=0;
    int sfd[count], nsfd, port=5000, ret;
    struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd[i]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfd[i]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

        //Setting Port Reusability....
        int opt=1;
        setsockopt(sfd[i], SOL_SOCKET, SO_REUSEADDR|SO_REUSEPORT, &opt, sizeof(opt));


        //ADDRESS INITIALIZATION
        //My assumptions : PORT 1 : 4001 | PORT 2 : 4002 | PORT 3 : 4003
        //My assumptions : IP : INADDR_ANY
        servaddr[i].sin_family=AF_INET;
        servaddr[i].sin_port=htons(port+i);
        servaddr[i].sin_addr.s_addr=htonl(INADDR_ANY);

        //BINDING....
        ret=bind(sfd[i], (struct sockaddr*)&servaddr[i], sizeof(servaddr[i]));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        // printf("Binding....\n");
        //LISTEN....
        ret=listen(sfd[i], 5);//Listen to at max 5 clients
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        // printf("Listening....\n");
        //POLL INITIALIZATION
        pfds[i].fd=sfd[i];
        pfds[i].events=POLLIN;
    }
    printf("Binded and listening successfully....\n");

    //COMPILING SERVICES....
    system("gcc sum_service.c -o s1");
    system("gcc minimum_service.c -o s2");
    system("gcc maximum_service.c -o s3");
    printf("Compiled services....\n");
    char* args[]={"", NULL};
    kill(shmptr->pid1, SIGUSR1);
    //POLLING....
    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    nsfd=accept(sfd[i], (struct sockaddr*)&cliaddr[i], &clilen);
                    if(nsfd<0){
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    char ip[INET_ADDRSTRLEN];
                    if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                        perror("inet_pton");
                        exit(EXIT_FAILURE);
                    }

                    printf("Connected to client-%d IP Address : %s Port Address : %d\n",i+1, ip, htons(cliaddr[i].sin_port));
                    printf("Clients connected : %d\n", ++connected);
                    int c=0;
                    c=fork();
                    if(c<0){//ERROR
                        perror("fork");
                        exit(EXIT_FAILURE);
                    }
                    else if(c>0){//PARENT
                        close(nsfd);
                    }
                    else if(c==0){//CHILD
                        printf("Hey..\n");
                        close(sfd[i]);
                        dup2(nsfd, 1);
                        dup2(nsfd, 0);
                        char service[20];
                        recv(nsfd, service, sizeof(service), 0);
                        // printf("%s", service);
                        args[0]=service;
                        execvp(args[0], args);
                    }
                }
            }
        }
    }

}