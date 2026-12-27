#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <pthread.h>
#include <string.h>

struct msg_hdr{
    long type;
    char data[100];
};

int main(){
    key_t key;
    int msqid;
    char s[40];

    struct msg_hdr msg;

    key=ftok("saik", 65);

    msqid=msgget(key, 0644|IPC_CREAT);
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    int status=msgrcv(msqid, &msg, sizeof(msg), 10, 0);
    if(status<0){
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    printf("Message received : %s", msg.data);
    
    return 0;
}