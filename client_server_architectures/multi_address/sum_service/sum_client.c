#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv)
{
	int PORT = 3000;
	char *serverIP = "127.0.0.1";
	char rbuff[1024]="", sbuff[1024]="";

	int sfd = socket(AF_INET, SOCK_STREAM, 0);
	
	if(sfd < 0){
		printf("Socket Error\n");
		exit(1);
	}
	
	struct sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(PORT);
	serverAddr.sin_addr.s_addr = inet_addr(serverIP);
	
	int status = connect(sfd, (struct sockaddr*) &serverAddr, sizeof(serverAddr));
	
	if(status < 0)
	{
		printf("Connection Error\n");
		exit(1);
	}
	
	printf("Connected to Server!\n");
	
	/*--------SERVICE FUNCTION----------*/
	
	send(sfd, "./s1", sizeof("./s1"), 0);
	
	int arr[] = {10, 20, 30, 40, 50};
	for(int i=0;i<5;i++)
	{
		char num[20];
		sprintf(num, "%d\n", arr[i]);
		strcat(sbuff, num);
	}
	
	printf("Message sent to server:\n%s", sbuff);
	send(sfd, sbuff, strlen(sbuff)+1, 0);
	
	int bytesRead = read(sfd, rbuff, sizeof(rbuff));
	rbuff[bytesRead] = '\0';
	printf("Message read from server: %s\n", rbuff);
	
	return 0;
}
