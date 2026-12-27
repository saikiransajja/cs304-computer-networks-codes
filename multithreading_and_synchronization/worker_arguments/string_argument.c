#include <pthread.h>
#include <stdio.h>

void* func(void *args){
    char *a=(char*) args;
    printf("The arguement is : %s\n", a);
    return NULL;
}

int main(){
    pthread_t thread;
    char buff[10];
    fgets(buff, 10, stdin);
    pthread_create(&thread, NULL, func, &buff);
    pthread_join(thread, NULL);
    printf("Main thread exitting\n");
    return 0;
}