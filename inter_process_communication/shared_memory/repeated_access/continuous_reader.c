#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main(){
    key_t key;
    key=ftok("shmfile", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0666);
    while(1){
        char *str=shmat(shmid, (void*)0, 0);
        printf("The data received from shared memory is : %s", str);
        shmdt(str);
        shmctl(shmid, IPC_RMID, NULL);
    }
    
    return 0;
}