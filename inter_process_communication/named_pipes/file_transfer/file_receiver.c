#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main(){
    int fd;
    char *myfifo="saisfifo";
    mkfifo(myfifo, 0666);
    char str[80];
    // while(1){
        fd=open(myfifo, O_RDONLY);
        read(fd, str, sizeof(str));
        printf("User : %s", str);
        close(fd);
    // }
}