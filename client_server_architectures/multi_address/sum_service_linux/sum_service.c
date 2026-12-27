#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main()
{
	int sum = 0, num;
	
	for(int i=0;i<5;i++)
	{
		scanf("%d", &num);
		sum += num;
	}
	
	printf("Sum = %d", sum);
	return 0;
}

