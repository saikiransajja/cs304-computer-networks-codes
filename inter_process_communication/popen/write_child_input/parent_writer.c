#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>

int main(){
    system("gcc child_reader.c -o u2");
    FILE* fp=popen("./u2", "w");
    int fd=fileno(fp);
    char buff[100]="Hello World!!";
    write(fd, buff, strlen(buff)+1);
    sleep(1);
    return 0;
}