#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

int main(){
	int infd=open("infile.txt", O_RDONLY);
	int outfd=open("outfile.txt", O_WRONLY);
	char buff[100];
	dup2(infd, STDIN_FILENO);
	gets(buff);
	printf("%s", buff);
	close(infd);
	close(outfd);
}
