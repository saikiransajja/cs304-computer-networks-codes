#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>

int main(){
	int a, b;
	int infd=open("infile.txt", O_RDONLY);
	char buff[20];
	dup2(infd, 0);
	read("input.txt", buff, 20);
	printf("%s\n", buff);
}
