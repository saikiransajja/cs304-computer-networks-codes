#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/un.h>
#include <sys/shm.h>
#include <signal.h>

struct msg_hdr  //msg queue structure
{
	long type;
	char data[100];
};

struct shmem{
    char buff[100];
    pid_t pid;
};

struct shmem* shmdata;



int main(){
    key_t key;
    key=ftok("shm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmdata = (struct shmem*)shmat(shmid, NULL, 0);

    char order[1000];
    scanf("%s", order);
    printf("Client : %s\n", order);

    struct msg_hdr msg;
	int msqid;
    kill(shmdata->pid, SIGUSR1);
    key=ftok("msgq", 65);
	msqid=msgget(key,IPC_CREAT|0666);  //opened msg queue with key
    
    msg.type=1;
    strcpy(msg.data, order);
    printf("Sending Message...\n");
    msgsnd(msqid,&msg,strlen(msg.data)+1,0);
    
}