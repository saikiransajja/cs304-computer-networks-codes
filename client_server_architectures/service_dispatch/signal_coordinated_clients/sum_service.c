#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main()
{
	int arr[5], sum=0;
    for(int i=0; i<5; i++){
        scanf("%d", &arr[i]);
    }
    for(int i=0; i<5; i++){
        sum+=arr[i];
    }
    printf("The sum of array elements is : %d", sum);
    return 0;
}

