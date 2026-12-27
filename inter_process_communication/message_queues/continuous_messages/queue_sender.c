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
        printf("Enter ur message : ");
        fgets(message.buff, sizeof(message.buff), stdin);
        message.type=1;
        msgsnd(msqid, &message, strlen(message.buff)+1, 0);
        printf("Message sent : %s\n", message.buff);
    }
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}