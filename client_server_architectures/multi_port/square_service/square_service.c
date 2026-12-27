#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main()
{
	int a;
    scanf("%d", &a);
    printf("%d\n", a*a);
    return 0;
}
