/*program to design fullduplex msg queue(user 1)*/
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/msg.h>

struct msg_hdr  //msg queue structure
{
	long mtype;
	char data[100];
};


int main()
{
	char s[30];
	struct msg_hdr msg1,msg2;
    key_t key;
	int msqid;

    key=ftok("messageq1", 65);
	msqid=msgget(key,IPC_CREAT|0644);  //opened msg queue with key
	if(msqid<0)
	{
		perror("msgget");
		return 0;
	}

	printf("%d\n",msqid);
	int c=0;
	c=fork();
	if(c>0)	
	{//parent//msg_snd
		while(1)
		{
			msg1.mtype=20;
			printf("me: ");
			scanf(" %[^\n]s",s);
			strcpy(msg1.data,s);
			msgsnd(msqid,&msg1,strlen(msg1.data)+1,0); /* sending user 1 parent data to user2 child process with mtype 2*/
			// perror("msgsnd");
		}
	}
	else
	{//child//msg_rcv

		while(1)
		{
			msgrcv(msqid,&msg2,sizeof(msg2),10,0);  /* recieving from user 2 parent data to user1 child process with mtype 3*/
			printf("\rstranger: %s\n",msg2.data);
			printf("me: ");
			fflush(stdout); //flushing output stearm to print me 
		}
	}
}