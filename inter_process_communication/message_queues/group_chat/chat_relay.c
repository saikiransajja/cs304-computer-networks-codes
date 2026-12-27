#include <stdio.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

struct msg_hdr  //msg queue
{
	long mtype;
	char data[100];
};

int main(){
    struct msg_hdr msg1, msg2;
    key_t key1, key2;
    int msqid1, msqid2;
    long user1_type=10;
    long user2_type=20;

    // user1toserver user2toserver
    
    key1=ftok("user1toserver", 65);
    key2=ftok("user2toserver", 65);

    msqid1=msgget(key1, IPC_CREAT|0644);
    msqid2=msgget(key2, IPC_CREAT|0644);
    int c=fork();
    if(c>0){//parent process
        while(1){
            msgrcv(msqid1, &msg1, sizeof(msg1), 11, 0);
            printf("Message received by server : %s\n", msg1.data);
            strcpy(msg2.data, msg1.data);
            msg2.mtype=20;
            printf("Sending the message to user2 : %s\n", msg2.data);
            msgsnd(msqid2, &msg2, strlen(msg2.data)+1, 0);
            wait(NULL);
        }
    }
    else{//child process
        while(1){
            msgrcv(msqid2, &msg2, sizeof(msg2), 21, 0);
            printf("Message received by server : %s\n", msg2.data);
            strcpy(msg1.data, msg2.data);
            msg1.mtype=10;
            printf("Sending the message to user2 : %s\n", msg1.data);
            msgsnd(msqid1, &msg1, strlen(msg1.data)+1, 0);
            wait(NULL);
        }
    }
}