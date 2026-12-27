#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
 
int main() {
 	int infd, num1, num2;
 	infd=open("infile.txt", O_RDONLY);
 	dup2(infd, STDIN_FILENO);
 	scanf("%d %d", &num1, &num2);
 	close(infd);
 	printf("The input numbers are %d and %d and their sum is : %d\n", num1, num2, num1+num2);
 	return 0;
}
