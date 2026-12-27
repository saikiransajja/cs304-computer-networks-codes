#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main(){
    key_t key; int shmid;
    key=ftok("saishm", 65);
    shmid=shmget(key, 1024, IPC_CREAT|0666);
    char *str=(char*) shmat(shmid, (void*)0, 0);
    printf("Message received from the shared memory : %s", str);
    shmdt(str);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}