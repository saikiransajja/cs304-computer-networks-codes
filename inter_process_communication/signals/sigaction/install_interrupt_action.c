#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void sighandler(int signo){
    printf("Signal no.%d occured...\n", signo);
}

int main(){
    struct sigaction sa;
    sa.sa_handler=&sighandler;
    sigfillset(&sa.sa_mask);
    sa.sa_flags=SA_RESTART;

    //declare the sigaction
    if(sigaction(SIGINT, &sa, NULL)==-1){
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    while(1){
        printf("Main function...\n");
        sleep(1);
    }
}