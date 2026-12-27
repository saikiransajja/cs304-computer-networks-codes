#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <signal.h>
#include <unistd.h>
#include <sys/msg.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

struct msg_hdr{
    char data[100];
    long type;
};

void handler(int signo){
    struct msg_hdr msg;
    key_t key=ftok("MyMSGQ", 65);
    int msqid=msgget(key, IPC_CREAT|0666);
    if(msqid==-1){
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    char buff[256];
    while(read(STDIN_FILENO, buff, sizeof(buff))>0){
        msg.type=signo;
        strcpy(msg.data, buff);
        msgsnd(msqid, &msg, sizeof(msg.data), 0);
    }

}

int main(){
    //p1 
    int pp[2];
    pipe(pp);
    int c1=fork();
    int fd1;
    char buff[100];
    if(c1>0){
        dup2(fd1, pp[1]);
        close(pp[0]);
        write(pp[1], buff, strlen(buff)+1);
    }
    else if(c1==0){
        dup2(0, pp[0]);
        close(pp[1]);
        char* args[]={"./p1", NULL};
        execv(args[0], args);
    }
    //p2
    int fd2;
    char *myfifo="myfifo";
    mkfifo(myfifo, 0666);
    fd2=open(myfifo, O_RDONLY);

    //p3
    int fd3;
    FILE* pipeP3=popen("./p3", "r");
    fd3=fileno(pipeP3);

    int c2=fork();
    int c3=fork();

    struct sigaction sa;
    sa.sa_handler=&handler;
    sigfillset(&sa.sa_mask);
    sa.sa_flags=0;
    sigaction(SIGUSR1, &sa, NULL);

    int pp2[2];
    int pp3[2];
    pipe(pp3);
    pipe(pp2);
    char buff3[256];
    while(1){
        if(c1>0&&c2>0&&c3>0){
            //write to S'
            close(pp2[1]);
            close(pp3[0]);
            read(pp2[0], buff3, sizeof(buff3));
            write(pp3[1], buff3, strlen(buff)+1);
        }
        else if(c1>0&&c2==0&&c3==0){
            //read from keyboard
            scanf("%s", buff3);
            close(pp2[0]);
            write(pp2[1], buff3, strlen(buff)+1);
        }
        else if(c1>0&&c2>0&&c3==0){
            //read from p1 -> fd1
            read(fd1, buff3, sizeof(buff3));
            close(pp2[0]);
            write(pp2[1], buff3, strlen(buff3)+1);
        }
        else if(c1>0&&c2==0&&c3>0){
            //read from p2 -> fd2
            read(fd2, buff3, sizeof(buff3));
            close(pp2[0]);
            write(pp2[1], buff3, strlen(buff3)+1);
        }
        else if(c1==0&&c2==0&&c3==0){
            //read from p3 -> fd3
            read(fd3, buff3, sizeof(buff3));
            close(pp2[0]);
            write(pp2[1], buff3, strlen(buff3)+1);
        }
        else if(c1==0&&c2>0&&c3==0){
            close(pp3[1]);
            read(pp3[0], buff3, sizeof(buff3));
            printf("The data received from parent : %s", buff);
        }
        pause();//wait for signal from P4
    }
}