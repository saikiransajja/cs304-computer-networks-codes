#include <stdio.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <string.h>

struct msg_hdr{
    long type;
    char buff[100];
};

int main(){
    key_t key;
    int msqid;
    struct msg_hdr message;
    key=ftok("saik", 65);
    msqid=msgget(key, 0666|IPC_CREAT);

    msgrcv(msqid, &message, sizeof(message), 10, 0);
    printf("Data received : %s", message.buff);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}