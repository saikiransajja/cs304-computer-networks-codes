#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
int i=1;
void handler(int signo){
    printf("Caught Interrupt Signal : %d\n", signo);
    signal(SIGINT,SIG_DFL);
    i++;
}

int main(){
    signal(SIGINT, handler);
    while(1){
        // printf("Going to sleep for 1 second\n");
        // sleep(1);
        if(i<=5){
            signal(SIGINT, handler);
        }
    }
}