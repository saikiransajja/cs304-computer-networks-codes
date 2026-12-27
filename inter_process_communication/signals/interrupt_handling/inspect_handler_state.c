#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void inth(int signo){
    printf("Caught the interrupt signal : %d\n", signo);
    void (*new_state)(int);
    new_state=signal(signo, SIG_DFL);
    printf("New signo : %d", new_state);
}

int main(){
    void (*old_state)(int);
    old_state=signal(SIGINT, inth);
    printf("Old signo : %d", old_state);
    while(1){
        printf("Going to sleep for 2 seconds....\n");
        sleep(2);
    }
    return 0;
}