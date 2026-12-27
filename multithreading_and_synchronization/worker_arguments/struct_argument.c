#include <pthread.h>
#include <stdio.h>

struct targs{
    int a;
    char b;
    float c;
};

void* func(void *args){
    struct targs* thread_arg=(struct targs*) args;
    int a=thread_arg->a;
    char b=thread_arg->b;
    float c=thread_arg->c;
    printf("Thread elements :\n %d\n %c\n %f\n", a, b, c);
    return NULL;
}

int main(){
    pthread_t thread;
    struct targs thread_arg;
    thread_arg.a=10;
    thread_arg.b='c';
    thread_arg.c=5.6;
    pthread_create(&thread, NULL, func, &thread_arg);
    pthread_join(thread, NULL);
}