#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

void readfile(int fd, char buff[]){
    int k;
    char ch[1];
    k=read(fd, ch, 1);
    while(k!=0){
        strncat(buff, ch, 1);//appending the read character at the end
        k=read(fd, ch, 1);
    }
    buff[strlen(buff)]='\0';
}

int main(){
    int sfd, tfd, otfd, outfd, itfd, infd;
    
    char *myfifo="GDBFIFO";
    mkfifo(myfifo, 0666);

    char gstr[1024];
    char buff1[1024]="", buff2[1024]="";
    sfd=open(myfifo, O_RDONLY);
    read(sfd, gstr, sizeof(gstr));
    
    tfd=open("tmp.c", O_WRONLY);
    write(tfd, gstr, strlen(gstr));

    otfd=open("tout.txt", O_WRONLY);

    infd=open("in.txt", O_RDONLY);

    system("gcc tmp.c -o tmp");
    int c=0;
    c=fork();
    if(c>0){
        wait(NULL);
        itfd=open("tout.txt", O_RDONLY);
        readfile(itfd, buff1);
        outfd=open("out.txt", O_RDONLY);
        readfile(outfd, buff2);
        if(strcmp(buff1, buff2)==0)
            printf("Success!!");
    }
    else{
        dup2(otfd, STDOUT_FILENO);
        dup2(infd, STDIN_FILENO);
        char *args[] = {"./tmp", NULL};
        execvp(args[0], args);
    }
}