#include <stdio.h>
#include <fcntl.h>
#include <string.h>

int main(){
	int fd=open("hello.txt", O_RDONLY);
	char *buff;
	fread(fd, buff, 20);
	printf("%s",buff);
}
