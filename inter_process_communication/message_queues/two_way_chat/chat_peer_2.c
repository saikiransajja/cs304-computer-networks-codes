#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_hdr // msg queue
{
	long mtype;
	char data[100];
};

int main()
{
	char s[30];
	key_t key;
	struct msg_hdr msg1, msg2;
	int msqid;

	key = ftok("messageq1", 65);
	msqid = msgget(key, IPC_CREAT | 0644); // opend msg queue with key 4
	if(msqid<0)
	{
		perror("msgget");
		return 0;
	}
	printf("%d\n",msqid);
	int c = 0;
	c = fork();
	if (c == 0)
	{ // child//msg_rcv
		while (1)
		{

			msgrcv(msqid, &msg1, sizeof(msg1), 20, 0); // recieving from user 1 parent data to user 2 child with mtype 2
			printf("\rstranger: %s\n", msg1.data);
			printf("me: ");
			fflush(stdout); // flushing output stream to print me
		}
	}
	else if (c > 0)
	{ // parent//msg_snd
		while (1)
		{
			msg2.mtype = 10;
			printf("me: ");
			scanf(" %[^\n]s", s);
			strcpy(msg2.data, s);
			msgsnd(msqid, &msg2, strlen(msg2.data) + 1, 0); // sending from user 2 parent data to user 1 child with mtype 3
			// perror("msgsnd");
		}
	}
}