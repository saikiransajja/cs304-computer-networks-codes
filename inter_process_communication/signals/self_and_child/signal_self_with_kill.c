#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int signo){
    printf("Working in handler function\n");
    sleep(1);
}

int main(){
    pid_t pid;
    pid=getpid();
    signal(SIGUSR1, handler);
    printf("Working in main function\n");
    sleep(1);
    kill(pid, SIGUSR1);
    printf("Working in main function\n");
    sleep(1);
}