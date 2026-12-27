#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(){
	int outf;
	int buff[100];
	gets(buff);
	printf("%s\n", buff);
	outf=open("otfile.txt", O_WRONLY);
	dup2(outf, STDOUT_FILENO);
	printf("File opened\n");
	close(outf);
	return 0;
}
