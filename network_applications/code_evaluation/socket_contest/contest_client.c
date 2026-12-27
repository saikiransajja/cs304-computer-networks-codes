#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>

int main(){
    int sfd, status;
    struct sockaddr_in servaddr;
    socklen_t clilen;

    //SOCKET
    if((sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP))<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //initializing the address of the port and IP
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4000);
    if(inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr)<=0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //connect...
    if((status=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr)))<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    //Sending PID
    pid_t pid=getpid();
    char id[20];
    sprintf(id, "%d", pid);
    send(sfd, id, strlen(id)+1, 0);
    printf("Sent pid : %d\n", pid);

    //Receiving Q no
    char msg[1024];
    bzero(msg, sizeof(msg));
    recv(sfd, msg, sizeof(msg), 0);
    printf("Got question : %s\n", msg);
    int qno; char question[20];
    sscanf(msg, "%d %s", &qno, question);
    close(sfd);

    sleep(2);
    //Connecting to v
    //SOCKET
    if((sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP))<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //initializing the address of the port and IP
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4501);
    if(inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr)<=0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //connect...
    if((status=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr)))<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    //Sending the code...
    if(qno==1){
        bzero(msg, sizeof(msg));
        strcpy(msg, "sum_submission.c");
        bzero(msg, sizeof(msg));
        int fd=open("sum_submission.c", O_RDONLY);
        read(fd, msg, sizeof(msg));
        printf("Sending Code to V....\n");
        send(sfd, msg, strlen(msg)+1, 0);
    }
    else if(qno==2){
        bzero(msg, sizeof(msg));
        strcpy(msg, "difference_submission_draft.c");
        bzero(msg, sizeof(msg));
        int fd=open("difference_submission_draft.c", O_RDONLY);
        read(fd, msg, sizeof(msg));
        printf("Sending Code to V....\n");
        send(sfd, msg, strlen(msg)+1, 0);
    }
}