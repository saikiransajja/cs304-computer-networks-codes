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
        msg.type=1;
        printf("Enter a message : ");
        fgets(msg.data, sizeof(msg.data), stdin);
        int status=msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
    }
    return NULL;
}

void* receive(void* args){
    int msqid=*(int *) args;
    struct msg_hdr msg;
    while(1){
        msgrcv(msqid, &msg, sizeof(msg), 1, 0);
        printf("\rMessage received : %s", msg.data);
        printf("Enter a message : ");
        fflush(stdout);
    }
}

int main(){
    key_t snd_key, rcv_key; int sndmsqid, rcvmsqid;
    pthread_t thread1, thread2;
    struct msg_hdr msg;

    snd_key=ftok("u1tou2", 65);
    rcv_key=ftok("u2tou1", 65);

    sndmsqid=msgget(snd_key, IPC_CREAT|0644);
    if(sndmsqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    rcvmsqid=msgget(rcv_key, IPC_CREAT|0644);
    if(rcvmsqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    if(pthread_create(&thread1, NULL, &send, &sndmsqid)!=0||pthread_create(&thread2, NULL, &receive, &rcvmsqid)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    msgctl(sndmsqid, IPC_RMID, NULL);
    msgctl(rcvmsqid, IPC_RMID, NULL);
    return 0;
}