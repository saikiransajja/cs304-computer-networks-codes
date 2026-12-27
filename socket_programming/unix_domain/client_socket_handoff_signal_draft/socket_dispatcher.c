#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/signal.h>
#include <sys/shm.h>
#include <string.h>

int send_fd(int sfd, int fd){
    struct msghdr msg;
    struct iovec iov[1];
    struct cmsghdr *cmsg=NULL;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    char data[1];

    memset(&msg, 0, sizeof(struct msghdr));
    memset(ctrl_buf, 0, CMSG_SPACE(sizeof(int)));

    data[0]=' ';
    iov[0].iov_base=data;
    iov[0].iov_len=sizeof(data);

    msg.msg_name=NULL;
    msg.msg_namelen=0;
    msg.msg_iov=iov;
    msg.msg_iovlen=1;
    msg.msg_controllen=CMSG_SPACE(sizeof(int));
    msg.msg_control=ctrl_buf;

    cmsg=CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level=SOL_SOCKET;
    cmsg->cmsg_type=SCM_RIGHTS;
    cmsg->cmsg_len=CMSG_LEN(sizeof(int));

    *((int*)CMSG_DATA(cmsg))=fd;
    return sendmsg(sfd, &msg, 0);
}

void handler(int signo){
    if(signo==SIGUSR1){
        ;
    }
}

struct memory{
    char buff[100];
    pid_t pid1, pid2;
};

struct memory* shmptr;

int main(int argc, char** argv){// ./server mypath
    int sfd, usfd, nsfd, unsfd, ret;
    struct sockaddr_in servaddr, cliaddr; struct sockaddr_un uaddr;
    socklen_t clilen=sizeof(cliaddr);

    // //----------------------------
    // key_t key; pid_t pid=getpid();
    // key=ftok("saisshm", 65);
    // int shmid=shmget(key, 1024, IPC_CREAT|0644);

    // shmptr = (struct memory*)shmat(shmid, NULL, 0);
    // shmptr->pid1=pid;
    // //---------------------------

    // signal(SIGUSR1, handler);

    //Socket....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(sfd<0||usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));
    optval = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address Initializations....
    //Connection Oriented
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4000);
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
    //UNIX Domain Sockets
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    unlink(argv[1]);
    strcpy(uaddr.sun_path, argv[1]);

    //Binding....
    ret=bind(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("socket bind");
        exit(EXIT_FAILURE);
    }
    ret=bind(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("uds bind");
        exit(EXIT_FAILURE);
    }
    printf("Binding....\n");

    //Listening....
    listen(sfd, 1);
    listen(usfd, 1);
    printf("Listening....\n");

    //Compilation....
    system("gcc connection_worker.c -o service");
    printf("Compiling Service....\n");

    //Accepting....
    // while(1){
        nsfd=accept(sfd, (struct sockaddr*)&cliaddr, &clilen);
        printf("Client Accepted....\n");
        int c=0;
        c=fork();
        if(c>0){
            wait(NULL);

            printf("Hola....\n");
            char msg[100]="Hello!!";
            send(nsfd, msg, strlen(msg)+1, 0);

            unsfd=accept(usfd, NULL, 0);
            printf("Connected to Service....\n");
            send_fd(unsfd, nsfd);

            bzero(msg, sizeof(msg));
            read(unsfd, msg, sizeof(msg));
            printf("Message from service : %s", msg);
        }
        else if(c==0){
            printf("Hey....\n");
            // char service[100];
            // char* args[]={"./service", " mypath", NULL};
            // execvp(args[0], args);
        }
    // }
}