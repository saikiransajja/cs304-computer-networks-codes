#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

int main(){
	char buff[100];
	int fd=open("infile.txt", O_RDONLY);
	FILE *fptr;
	fptr=fopen("infile.txt", "r");
	fgets(buff, 100, fptr)
	printf("%s\n", buff);
}
