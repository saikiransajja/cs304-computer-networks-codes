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

void hfunc(int signo)
{
    printf("signalled2\n");
}

int main()
{
    signal(SIGUSR1, hfunc);
    printf("2 current pid:%d\ncurrent gid:%d %d %d %d\n", getpid(), getpgrp(), getpgid(getpid()), getgid(), getegid());
    int shmid = shmget(10001, 1024, 0666 | IPC_CREAT);
    pid_t *x = (int *)shmat(shmid, (void *)0, 0);
    pid_t maingid = *x;
    printf("gid recieved %d\n", maingid);
    int note = setpgid(getpid(), maingid);
    if (note == -1)
    {

        perror("setpgid");
    }
    // if (ioctl(0, TIOCSPGRP, &maingid) == -1)
    // {
    //     perror("ioctl");
    //     exit(EXIT_FAILURE);
    // }
    // else
    // {
    //     printf("success\n");
    // }
    printf("current pid:%d\ncurrent gid:%d %d %d %d\n", getpid(), getpgrp(), getpgid(getpid()), getgid(), getegid());
    while (1)
    {
    }

    return 0;
}