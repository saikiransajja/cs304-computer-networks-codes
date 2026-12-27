#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <pthread.h>
#include <string.h>

struct msg_hdr{
    long type;
    char data[256];
};

void* receive(void *args){
    int msqid=*(int*)args;
    struct msg_hdr msg;
    while(1){
        int status=msgrcv(msqid, &msg, sizeof(msg), 10, 0);
        if(status<0){
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }
        else
            printf("Message received : %s", msg.data);
    }
    return NULL;
}

int main(){
    key_t key; int msqid; pthread_t thread1;

    key=ftok("saik", 65);

    msqid=msgget(key, 0644|IPC_CREAT);
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    if(pthread_create(&thread1, NULL, &receive, &msqid)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}