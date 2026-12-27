#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/un.h>
#include <sys/shm.h>
#include <signal.h>

struct memory{
    char buff[100];
    pid_t pid1, pid2;
};

struct memory* shmptr;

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

int recv_fd(int sfd){
    struct msghdr msg;
    struct iovec iov[1];
    struct cmsghdr *cmsg=NULL;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    char data[1];

    memset(&msg, 0, sizeof(struct msghdr));
    memset(ctrl_buf, 0, CMSG_SPACE(sizeof(int)));

    iov[0].iov_base=data;
    iov[0].iov_len=sizeof(data);

    msg.msg_name=NULL;
    msg.msg_namelen=0;
    msg.msg_control=ctrl_buf;
    msg.msg_controllen=CMSG_SPACE(sizeof(int));
    msg.msg_iov=iov;
    msg.msg_iovlen=1;

    recvmsg(sfd, &msg, 0);
    cmsg=CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level=SOL_SOCKET;
    cmsg->cmsg_type=SCM_RIGHTS;
    cmsg->cmsg_len=CMSG_LEN(sizeof(int));

    return *((int*)CMSG_DATA(cmsg));
}

void handler(int signo){
    if(signo==SIGUSR1){
        printf("sfd receiving....\n");
    }
}

int main(int argc, char** argv){
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr = (struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid2=pid;
    printf("Waiting for the sfd to be free....\n");
    pause();

    int usfd, sfd, ret;
    struct sockaddr_in servaddr;
    struct sockaddr_un uaddr;

    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
    }

//---Connection Oriented-----------------------------------------
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4000);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

//---UNIX SOCKET DOMAIN-------------------------------------------
    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address Initialization....
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    // unlink(argv[1]);
    strcpy(uaddr.sun_path, "mypath");

    //Connect....
    ret=connect(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    sfd=recv_fd(usfd);
    printf("Received fd....\n");

    //Connect to the server....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected Successfully...\n");
}