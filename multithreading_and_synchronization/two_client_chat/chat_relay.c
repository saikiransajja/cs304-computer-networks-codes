#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <pthread.h>
#include <string.h>

struct msg_hdr{
    long type;
    char data[256];
};

struct msqids{
    int msqid1;
    int msqid2;
};

void* threadu1(void* args){
    struct msqids* msq=(struct msqids *)args;
    struct msg_hdr msg1, msg2;
    while(1){
        int status1=msgrcv(msq->msqid1, &msg1, sizeof(msg1), 11, 0);
        printf("Message received from user1 : %s", msg1.data);
        msg2.type=20;
        strcpy(msg2.data, msg1.data);
        int status2=msgsnd(msq->msqid2, &msg2, strlen(msg2.data)+1, 0);
        printf("Sending message to user2 : %s", msg2.data);
    }
    
    return NULL;
}

void* threadu2(void* args){
    struct msqids* msq=(struct msqids *)args;
    struct msg_hdr msg1, msg2;
    while(1){
        int status1=msgrcv(msq->msqid1, &msg1, sizeof(msg1), 21, 0);
        printf("Message received from user2 : %s", msg1.data);
        msg2.type=10;
        strcpy(msg2.data, msg1.data);
        int status2=msgsnd(msq->msqid2, &msg2, strlen(msg2.data)+1, 0);
        printf("Sending message to user1 : %s", msg2.data);
    }
    return NULL;
}

int main(){
    key_t key1, key2, key3, key4;
    int msqid1, msqid2, msqid3, msqid4;
    pthread_t thread1, thread2, thread3, thread4;
    key1=ftok("u1toserv", 65);
    key2=ftok("u2toserv", 66);
    key4=ftok("u1toserv", 66);
    key3=ftok("u2toserv", 65);
    msqid1=msgget(key1, IPC_CREAT|0644);
    if(msqid1<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    msqid2=msgget(key2, IPC_CREAT|0644);
    if(msqid2<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    msqid3=msgget(key3, IPC_CREAT|0644);
    if(msqid3<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    msqid4=msgget(key4, IPC_CREAT|0644);
    if(msqid4<0){
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    struct msqids msgq1, msgq2;
    msgq1.msqid1=msqid1;
    msgq1.msqid2=msqid2;
    
    msgq2.msqid1=msqid3;
    msgq2.msqid2=msqid4;

    if(pthread_create(&thread1, NULL, &threadu1, &msgq1)||pthread_create(&thread2, NULL, &threadu2, &msgq2)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}