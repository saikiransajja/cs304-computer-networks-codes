#include <stdio.h>
#include <signal.h>

void handler(int signo){
    printf("I raised a signal\n");
}

int main(){
    signal(SIGINT, handler);
    while(1){
        signal(SIGINT, handler);
    }
    return 0;
}