#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    char *args[]={"ls", "-a",  NULL};
    int c=0;
    c=fork();
    if(c>0){
        wait(NULL);
    }
    if(c==0){
        printf("Executing ls...\n");
        execvp(args[0], args);
    }
}