#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

struct memory{
    char buff[100];
    pid_t pid1, pid2;
};

struct memory* shmptr;

void handler(int signo){
    if(signo==SIGUSR2){
        printf("User2 : Message received from user1 : %s", shmptr->buff);
    }
    return;
}

int main(){
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);

    shmptr=(struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid2=pid;
    signal(SIGUSR2, handler);
    while(1){
        printf("Waiting for message from user1...\n");
        pause();
        printf("Enter a message : ");
        fgets(shmptr->buff, sizeof(shmptr->buff), stdin);
        kill(shmptr->pid1, SIGUSR1);
    }
    shmdt((void *)shmptr);
    shmctl(shmid, IPC_RMID, NULL);
}