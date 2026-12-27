#include <stdio.h>
#include <sys/msg.h>
#include <sys/ipc.h>

struct msg_hdr{
    long type;
    char buff[100];
} message;

int main(){
    key_t key;
    int msqid;

    key=ftok("saik", 65);
    msqid=msgget(key, 0666|IPC_CREAT);

    msgrcv(msqid, &message, sizeof(message), 10, 0);
    printf("Data received : %s", message.buff);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}