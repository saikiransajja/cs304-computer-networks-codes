#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <poll.h>
#include <unistd.h>
#include <fcntl.h>

int main(){
    int fd1=open("infile1.txt", O_RDONLY);
    int fd2=open("infile2.txt", O_RDONLY);
    int fd3=open("infile3.txt", O_RDONLY);
    struct pollfd pfds[3];
    pfds[0].fd=fd1;
    pfds[0].events=POLLIN;
    pfds[1].fd=fd2;
    pfds[1].events=POLLIN;
    pfds[2].fd=fd3;
    pfds[2].events=POLLIN;
    while(1){
        int ret=poll(pfds, 3, 10000);
        if(ret>0){
            for(int i=0; i<3; i++){
                if(pfds[i].revents&&POLLIN){
                    char buff[256];
                    int bread=read(pfds[i].fd, buff, 5);
                    if(bread>0){
                        buff[bread]='\0';
                        printf("Read from fd %d : %s\n", pfds[i].fd, buff);
                    }
                }
            }
        }
    }
    return 0;
}