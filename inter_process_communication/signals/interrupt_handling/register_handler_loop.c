#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
// int i=1;
void handler(int signo){
    printf("Caught Interrupt Signal : %d\n", signo);
    signal(SIGINT,SIG_DFL);
    // i++;
}

int main(){
    signal(SIGINT, handler);
    int x=5;
    while(x--){
        signal(SIGINT, handler);
    }
}