#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct msg_hdr
{
    long type;
    char buff[512];
} message;

int main()
{
    key_t key;
    int msqid;
    key = ftok("aaaa", 65);
    msqid = msgget(key, 0666 | IPC_CREAT);
    while(1){
        printf("Waiting for a message from user1...\n");
        int ret=msgrcv(msqid, &message, sizeof(message.buff), 1, 0);
        printf("Message received : %s and ret value : %d\n", message.buff, ret);
    }
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}
