#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int signo){//handling the registered signal
    printf("Working in handler function\n");
    sleep(1);
}

int main(){
    signal(SIGUSR1, handler);//registering the signal
    printf("Working in main function\n");
    sleep(1);
    raise(SIGUSR1);
    printf("Working in main function\n");
}