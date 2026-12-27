#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>

struct msg_hdr
{
	long type;
	char data[100];
};

int main(){

    //Connect to client
    int sfd, nsfd, status;
    struct sockaddr_in servaddr, cliaddr;
    int clilen=sizeof(cliaddr);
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
    servaddr.sin_port=htons(4501);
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

    while(1){
    key_t key;
    struct msg_hdr msg;
    key=ftok("rv", 65);
    int msqid=msgget(key, IPC_CREAT|0644);
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    // pthread_t thread1, thread2;
    // if(pthread_create(&thread1, NULL, &receive, &msqid)==-1){
    //     perror("pthread_create");
    //     exit(EXIT_FAILURE);
    // }
    msgrcv(msqid, &msg, sizeof(msg), 1, 0);
    printf("\rMessage received : %s\n", msg.data);

    int qno;
    char clientname[100];

    sscanf(msg.data, "%d %s", &qno, clientname);
    printf("Client : %s\n", clientname);
    printf("Checking Question no : %d\n", qno);

    //accept....
    if((nsfd=accept(sfd, (struct sockaddr*)&cliaddr, (socklen_t*)&clilen))<0){
        // perror("accept");
        exit(EXIT_FAILURE);
    }
    printf("Client Accepted...\n");
    char code[1024];
    int k=recv(nsfd, code, sizeof(code), 0);
    code[k]='\0';
    // printf("Received code from client : %s\n", code);
    int testfd=open("test.c", O_WRONLY);
    printf("Opening....\n");
    write(testfd, code, strlen(code));
    printf("Writing....\n");
    
    system("gcc test.c -o test");
    printf("System....\n");
    int c=0;
    c=fork();
    if(c>0){
        wait(NULL);
        char buff1[1024];
        char buff2[1024];

        if(qno==1){
            int comp1fd=open("out1.txt", O_RDONLY);
            int comp2fd=open("test.txt", O_RDONLY);
            printf("Reading1....\n");
            int k1=read(comp1fd, buff1, sizeof(buff1));
            buff1[k1]='\0';
            printf("Reading1....\n");
            int k2=read(comp2fd, buff2, sizeof(buff2));
            buff2[k2]='\0';
        }
        else if(qno==2){
            int comp1fd=open("out2.txt", O_RDONLY);
            int comp2fd=open("test.txt", O_RDONLY);
            printf("Reading2....\n");
            int k1=read(comp1fd, buff1, sizeof(buff1));
            buff1[k1]='\0';
            printf("Reading2....\n");
            int k2=read(comp2fd, buff2, sizeof(buff2));
            buff2[k2]='\0';
        }
        if(strcmp(buff1, buff2)==0){
            char message[1024];
            sprintf(message, "%s has been selected", clientname);
            msg.type=2;
            strcpy(msg.data, message);
            printf("Sending Final Message to Server 1....\n");
            msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
            bzero(buff1, sizeof(buff1));
            bzero(buff2, sizeof(buff2));
        }
        else if(strcmp(buff1, buff2)!=0){
            char message[1024];
            sprintf(message, "%s has been rejected", clientname);
            msg.type=2;
            strcpy(msg.data, message);
            printf("Sending Final Message to Server 2....\n");
            msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
            bzero(buff1, sizeof(buff1));
            bzero(buff2, sizeof(buff2));
        }
    } else if(c==0){
        printf("Executing Test Code....\n");
        char* args[]={"./test", NULL};
        execvp(args[0], args);
    }
    }
}