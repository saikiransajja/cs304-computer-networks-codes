#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <pthread.h>

struct msg_hdr{
	long type;
	char data[100];
};

struct client{
    struct sockaddr_in cliaddr;
    char identifier[20];
};

struct thread_data{
    int msqid;
    char message[100];
};

void* send_msg(void* args){
    struct thread_data* thread=(struct thread_data*)args;
    struct msg_hdr msg;
    msg.type=1;
    strcpy(msg.data, thread->message);
    int status=msgsnd(thread->msqid, &msg, strlen(msg.data)+1, 0);
    return NULL;
}

int main(){

    key_t key;
    struct msg_hdr msg;
    key=ftok("rv", 65);
    int msqid=msgget(key, IPC_CREAT|0644);
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    pthread_t thread1, thread2;

    int count=10, connected=0;
    int sfd[count], nsfd, port=4000, ret;
    struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct client clients[10];

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd[i]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfd[i]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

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
    }
    printf("Binded and listening successfully....\n");

    char* args[]={"", NULL};
    while(1){
        //ACCEPT CONNECTIONS FROM CLIENTS....
        nsfd=accept(sfd[connected], (struct sockaddr*)&clients[connected].cliaddr, &clilen);
        if(nsfd<0){
            // perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Clients connected : %d\n", connected+1);
        int c=0;
        c=fork();
        if(c<0){//ERROR
            perror("fork");
            exit(EXIT_FAILURE);
        }
        else if(c>0){//PARENT
            // close(nsfd);
            wait(NULL);
        }
        else if(c==0){//CHILD
            printf("Hey..\n");
            close(sfd[connected]);
            // dup2(nsfd, 1);
            // dup2(nsfd, 0);
            char id[20];
            recv(nsfd, id, sizeof(id),0);
            printf("Received pid : %s\n", id);
            strcpy(clients[connected].identifier,id);
            for(int i=0; i<connected; i++){
                if(strcmp(clients[i].identifier, id)==0){
                    printf("Sorry, the process already connected\n");
                    break;
                }
            }
            //Random Question....
            int qno=(rand()-rand())%2+1;
            // qno=1;
            char question[50];
            if(qno==1){
                sprintf(question, "%d %s", qno, "Q1");
            }
            else {
                sprintf(question, "%d %s", qno, "Q2");
            }
            send(nsfd, question, sizeof(question), 0);
            printf("Sent to client question : %s\n", question);
            // printf("%s", service);
            // args[0]=service;
            // if(qno==1){
            //     strcpy(args[0], "sum_solution.c");
            // }
            // execvp(args[0], args);
            //send message to process v
            struct thread_data thread;
            thread.msqid=msqid;
            bzero(question, sizeof(question));
            sprintf(question, "%d C%d", qno, connected);
            strcpy(thread.message, question);
            thread.msqid=msqid;
            if(pthread_create(&thread1, NULL, &send_msg, &thread)==-1){
                perror("pthread_create");
                exit(EXIT_FAILURE);
            }
            msgrcv(msqid, &msg, sizeof(msg), 2, 0);
            printf("\rMessage received : %s\n", msg.data);
            // connected++;
            // msgctl(msqid, IPC_RMID, NULL);
        }
        
    }
}