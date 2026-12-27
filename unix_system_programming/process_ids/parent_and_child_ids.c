#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
    pid_t c;
    if((c=fork())<0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(c>0){
        printf("Parent process : %d of child : %d\n", getpid(), c);
    }
    else if(c==0){
        printf("Child process : %d of parent : %d\n", getpid(), getppid());
    }
    return 0;
}