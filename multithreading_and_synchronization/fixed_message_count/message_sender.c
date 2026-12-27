#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 256

struct msgbuffer
{
    long type;
    char msgtext[MAX_MSG_SIZE];
};

void *send_messages(void *arg)
{
    int msqid = *(int *)arg; char s[40];
    struct msgbuffer message;
    int i=20;
    while (i--)
    {
        printf("Enter a message to send to the server \n: ");
        fgets(message.msgtext, sizeof(message.msgtext), stdin);
        // if (strcmp(message.msgtext, "exit\n") == 0)
        // {
        //     break;
        // }
        message.type = 1;
        msgsnd(msqid, &message, strlen(message.msgtext) + 1, 0);
    }
    return NULL;
}

int main()
{
    key_t key = ftok("/tmp", 'B');
    if (key == -1)
    {
        perror("ftok");
        exit(1);
    }

    int msqid = msgget(key, IPC_CREAT|0666);
    if (msqid == -1)
    {
        perror("msgget");
        exit(1);
    }
    pthread_t send_thread;
    if (pthread_create(&send_thread, NULL, send_messages, &msqid) != 0){
        perror("pthread_create");
        exit(1);
    }
    pthread_join(send_thread, NULL);
    return 0;
}