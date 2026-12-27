#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
    int c=0;
    c=fork();
    if(c>0){
        wait(NULL);
    }
    else if(c==0){
        char* args[]={"ls", "-a", NULL};
        execvp(args[0], args);
    }
}
