#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
struct sigaction sa;
void sighandler(int signo){
    printf("Signal no.%d occured...\n", signo);
    sa.sa_handler=SIG_DFL;
    sigaction(SIGINT, &sa, NULL);
}

int main(){
    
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