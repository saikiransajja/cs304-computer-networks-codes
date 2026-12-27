#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

int main(){
    key_t key;
    key=ftok("shmfile", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0666);
    while(1){
        char *str=(char *)shmat(shmid, (void*)0, 0);
        printf("Enter a message : ");
        fgets(str, sizeof(str), stdin);
        printf("Data written in shared memory : %s", str);
        shmdt(str);
    }
    
    return 0;
}