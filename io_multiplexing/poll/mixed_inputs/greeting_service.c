#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main()
{
	char data[200]="Hey";
    // scanf("%s", data);
    // printf("hello");
    printf("E : %s", data);
    return 0;
}

