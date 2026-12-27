#include <stdio.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <string.h>

struct msg_hdr
{
    long type;
    char buff[100];
};

int main()
{
    key_t key;
    int msqid;
    struct msg_hdr message;
    key = ftok("saik", 65);
    msqid = msgget(key, 0666 | IPC_CREAT);

    printf("Type message : ");
    // fgets(message.buff, 10, stdin);
    scanf("%s", message.buff);
    message.type = 10;
    msgsnd(msqid, &message, strlen(message.buff)+1, 0);
    
    printf("Message sent : %s", message.buff);
    return 0;
}