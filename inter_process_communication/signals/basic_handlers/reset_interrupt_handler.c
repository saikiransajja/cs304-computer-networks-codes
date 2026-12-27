#include <stdio.h>
#include <signal.h>

void handler(int signo){
    printf("I raised a signal\n");
    signal(SIGINT, SIG_DFL);
}

int main(){
    signal(SIGINT, handler);
    while(1){
        ;
    }
    return 0;
}