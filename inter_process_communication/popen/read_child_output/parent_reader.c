#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>

int main(){
    system("gcc child_writer.c -o u2");
    FILE* fp=popen("./u2", "r");
    int fd=fileno(fp);
    char buff[100];
    read(fd, buff, sizeof(buff));
    printf("The data read is : %s", buff);
    return 0;
}