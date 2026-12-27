#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void handler(){
    printf("I raised a signal");
    return;
}

int main(){
    signal(SIGUSR1, handler);
    raise(SIGUSR1);
    return 0;
}