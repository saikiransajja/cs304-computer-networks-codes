#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main(){
    pid_t pid=fork();
    if(pid==0){
        while(1){
            printf("Printing something \n");
            usleep(50000);
        }
    }
    else if(pid>0){
        kill(pid, SIGSTOP);
        int t;
        printf("Enter the time you want to sleep : ");
        scanf("%d", &t);
        while(t>0){
            kill(pid, SIGCONT);
            sleep(t);
            kill(pid, SIGSTOP);
            printf("Enter the time you want to sleep : ");
            scanf("%d", &t);
        }
        kill(pid, SIGKILL);
        wait(NULL);
    }
    return 0;
}