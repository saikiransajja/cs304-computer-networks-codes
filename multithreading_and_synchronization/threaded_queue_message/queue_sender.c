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

void* func(void *args){
    int msqid=*(int *)args;
    char s[40];

    struct msg_hdr msg;
    msg.type=10;
    printf("Type message : ");
    scanf("%[^\n]s", s);
    strcpy(msg.data, s);
    int status=msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
    if(status<0){
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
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
    return 0;
}