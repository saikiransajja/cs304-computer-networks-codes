#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuffer
{
    long type;
    char msgtext[256];
};

void *send_messages(void *arg)
{
    int msqid = *(int *)arg;
    struct msgbuffer message;

    while (1)
    {
        printf("Type your message : ");
        fgets(message.msgtext, sizeof(message.msgtext), stdin);
        if (strcmp(message.msgtext, "exit\n") == 0)
            break;
        message.type = 1;
        msgsnd(msqid, &message, strlen(message.msgtext) + 1, 0);
    }
    return NULL;
}

void *receive_responses(void *arg)
{
    int msqid = *(int *)arg;
    struct msgbuffer response;
    while (1)
    {
        msgrcv(msqid, &response, sizeof(struct msgbuffer) - sizeof(long), 0, 0);
        printf("Received from server: %s\n", response.msgtext);
    }

    return NULL;
}

int main()
{
    key_t rcvkey = ftok("/tmp", 'X');
    if (rcvkey == -1)
    {
        perror("ftok");
        exit(1);
    }
    key_t sendkey = ftok("/tmp", 'B');
    if (sendkey == -1)
    {
        perror("ftok");
        exit(1);
    }

    int rcvmsqid = msgget(rcvkey, IPC_CREAT | 0666);
    if (rcvmsqid == -1)
    {
        perror("msgget");
        exit(1);
    }
    int sndmsqid = msgget(sendkey, IPC_CREAT | 0666);
    if (sndmsqid == -1)
    {
        perror("msgget");
        exit(1);
    }
    
    pthread_t send_thread, receive_thread;
    if (pthread_create(&send_thread, NULL, send_messages, &sndmsqid) != 0 ||
        pthread_create(&receive_thread, NULL, receive_responses, &rcvmsqid) != 0)
    {
        perror("pthread_create");
        exit(1);
    }

    pthread_join(send_thread, NULL);
    pthread_join(receive_thread, NULL);
    return 0;
}
