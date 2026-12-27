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

void* send(void* args){
    int msqid=*(int *)args; char s[30];
    struct msg_hdr msg;
    while(1){
        printf("Type message : ");
        fgets(msg.data, sizeof(msg.data), stdin);
        msg.type=10;
        int status=msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
        if(status<0){
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }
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

    if(pthread_create(&thread1, NULL, &send, &msqid)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}