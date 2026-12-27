#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main(){
    int c=fork();
    if(c>0){
        printf("The parent process started...\n");
        sleep(2);
        printf("Going to kill the child preoces...\n");
        kill(c, SIGKILL);
    }
    if(c==0){
        printf("The child process started...\n");
        sleep(2);
    }
}