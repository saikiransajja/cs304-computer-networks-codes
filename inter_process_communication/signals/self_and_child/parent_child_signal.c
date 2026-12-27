#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void parent_handler(int signo){
    printf("Parent : Received a response signal from child\n");
    sleep(1);
}

void child_handler(int signo){
    printf("Child : Received a response signal from parent\n");
    sleep(1);
    kill(getppid(), SIGUSR1);
}

int main(){
    pid_t pid;
    pid=fork();
    if(pid<0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if(pid==0){//child process
        signal(SIGUSR1, child_handler);
        printf("Child : Waiting for the signal\n");
        pause();
    }
    else{//parent process
        signal(SIGUSR1, parent_handler);
        sleep(1);
        printf("Parent : Sending signal to child\n");
        sleep(1);
        kill(pid, SIGUSR1);
        printf("Parent : Waiting for response\n");
        pause();
    }
    return 0;
}