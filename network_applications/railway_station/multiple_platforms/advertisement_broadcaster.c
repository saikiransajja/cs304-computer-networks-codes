#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

struct msg_hdr  //msg queue structure
{
	long type;
	char data[100];
};

struct memory* shmptr;

int main(){
    char data[100]="Advertisement";
    //Message Queue Definition....
    struct msg_hdr msg;
    key_t key1;
    key1=ftok("msgq", 65);
    int msqid=msgget(key1,IPC_CREAT|0644);  //opened msg queue with key

    while(1){
        msg.type=1;
        strcpy(msg.data, data);
        msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
        msg.type=2;
        msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
        msg.type=3;
        msgsnd(msqid, &msg, strlen(msg.data)+1, 0);
        sleep(2);
    }

}