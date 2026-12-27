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

void *receive_messages(void *arg)
{
    int msqid=*(int *)arg;
    struct msgbuffer buffer;
    while (1)
    {
        ssize_t bytes_read = msgrcv(msqid, &buffer, sizeof(buffer), 0, 0);
        printf("Received from client %d : %s", (int)buffer.type, buffer.msgtext);
    }

    return NULL;
}

int main()
{
    int server_mq_ids[3];
    int msqid;
    key_t key;
    key=ftok("/tmp", 'B');
    if(key==-1){
        perror("ftok");
        exit(EXIT_FAILURE);
    }
    msqid=msgget(key, IPC_CREAT|0666);
    if(msqid==-1){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    pthread_t thread;
    if(pthread_create(&thread, NULL, &receive_messages, &msqid)){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread, NULL);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}