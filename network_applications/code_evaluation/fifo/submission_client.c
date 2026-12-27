#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(){
    int cfd;
    int sfd;
    char *myfifo="GDBFIFO";

    cfd=open("array_sum_submission.c", O_RDONLY);
    char buff[1024];
    read(cfd, buff, sizeof(buff));

    mkfifo(myfifo, 0666);
    sfd=open(myfifo, O_WRONLY);
    write(sfd, buff, strlen(buff)+1);
    close(sfd);
}