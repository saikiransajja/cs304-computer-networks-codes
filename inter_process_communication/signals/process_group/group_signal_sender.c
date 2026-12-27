#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <errno.h>

const char *explain_ioctl(int fildes, int request, void *data);
const char *explain_errno_ioctl(int errnum, int fildes, int request, void *data);
void explain_message_ioctl(char *message, int message_size, int fildes, int request, void *data);
void explain_message_errno_ioctl(char *message, int message_size, int errnum, int fildes, int request, void *data);

int *x;

void hfunc(int signo)
{
    printf("signalled1\n");
}

int main()
{
    /*ggid=10000;
    //printf("current pid:%d\ncurrent gid:%d\n",getpid(),getpgrp());
    int shmid=shmget(10001,1024,0666|IPC_CREAT);
    int* x=(int*) shmat(shmid,(void*)0,0);
    *x=getpid();
    struct sigaction action;
    action.sa_sigaction=hfunc;
    action.sa_flags=SA_SIGINFO;
    sigaction(SIGUSR1,&action,NULL);
    while(1){

    }
    */
    signal(SIGUSR1, hfunc);
    int shmid = shmget(10001, 1024, 0666 | IPC_CREAT);
    x = (int *)shmat(shmid, (void *)0, 0);
    *x = getpgrp();
    printf("%d %d\n", getpid(), getpgrp());
    sleep(2);
    killpg(getpgrp(), SIGUSR1);
    printf("sent signal\n");
    while (1)
    {
    }
    return 0;
}