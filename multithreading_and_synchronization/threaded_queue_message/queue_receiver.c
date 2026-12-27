#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <pthread.h>

struct msg_hdr{
    long type;
    char data[100];
};

void* func(void* args){
    int msqid=*(int *) args;
    struct msg_hdr msg;
    int status=msgrcv(msqid, &msg, sizeof(msg), 10, 0);
    if(status<0){
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    printf("Message received : %s", msg.data);
    return NULL;
}

int main(){
    key_t key; int msqid; pthread_t thread;
    key=ftok("saik", 65);
    msqid=msgget(key, IPC_CREAT|0644);
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    pthread_create(&thread, NULL, &func, &msqid);
    pthread_join(thread, NULL);
}