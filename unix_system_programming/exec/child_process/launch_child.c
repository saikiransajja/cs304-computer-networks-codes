#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int c=0;
    c=fork();
    if(c>0){
        wait(NULL);
        printf("This is parent process\n");
    }
    else if(c==0){
        printf("This is child process\n");
        char *args[]={"./p2", NULL};
        execvp(args[0], args);
        printf("End of child process");
    }
    return 0;
}