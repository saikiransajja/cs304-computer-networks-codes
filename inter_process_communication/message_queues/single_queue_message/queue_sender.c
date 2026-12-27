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

int main(){
    int msqid;
    key_t key;
    char s[30];

    key=ftok("saik", 65);

    msqid=msgget(key, 0644|IPC_CREAT);
    
    if(msqid<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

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
    printf("Message sent : %s", msg.data);
    return 0;
}