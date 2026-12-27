#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

int main()
{
    int fd, fdin, k;
    char *myfifo = "saisfifo";
    mkfifo(myfifo, 0666);
    char c[80];
    fdin=open("infile.txt", O_RDONLY);
    k=read(fdin, c, sizeof(c));

    fd=open(myfifo, O_WRONLY);
    write(fd, c, strlen(c)+1);
    close(fd);
}