#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <pthread.h>
#include <string.h>

struct msg_hdr{
    long type;
    char data[256];
};

void* send(void* args){
    int msqid=*(int *)args;
    struct msg_hdr msg;
    while(1){
        msg.type=11;
        printf("Type a message : ");
        fgets(msg.data, sizeof(msg.data), stdin);
        int status=msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
    }
    return NULL;
}

void* receive(void* args){
    int msqid=*(int *)args;
    struct msg_hdr msg;
    while(1){
        int status=msgrcv(msqid, &msg, sizeof(msg), 10, 0);
        printf("\rmessage received : %s", msg.data);
    }
}

int main(){
    key_t key1, key2; int msqid1, msqid2; pthread_t thread1, thread2;
    key1=ftok("u1toserv", 65);//sending type
    key2=ftok("u1toserv", 66);//receiving type

    msqid1=msgget(key1, IPC_CREAT|0644);
    if(msqid1<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    msqid2=msgget(key2, IPC_CREAT|0644);
    if(msqid2<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    if(pthread_create(&thread1, NULL, &send, &msqid1)!=0||pthread_create(&thread2, NULL, &receive, &msqid2)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    msgctl(msqid1, IPC_RMID, NULL);
    msgctl(msqid2, IPC_RMID, NULL);
    return 0;
}