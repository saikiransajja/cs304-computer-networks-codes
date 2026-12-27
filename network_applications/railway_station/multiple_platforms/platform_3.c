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

struct msg_hdr  //msg queue structure
{
	long type;
	char data[100];
};

struct memory{
    char buff[100];
    pid_t pid1, pid2;
    int status1, status2, status3;
};

struct memory* shmptr;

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

void* ads(void* args){
    int msqid=*(int *)args;
    struct msg_hdr msg;
    while(1){
        int status=msgrcv(msqid, &msg, sizeof(msg), 1, 0);
        printf("\r%s\n", msg.data);
    }
}

int main(){
    //Threads....
    pthread_t thread1, thread2;

    //Message Queue Definition....
    struct msg_hdr msg;
    key_t key1;
    key1=ftok("msgq", 65);
    int msqid=msgget(key1,IPC_CREAT|0644);  //opened msg queue with key

    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr = (struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid2=pid;
    shmptr->status3=0;
    int usfd, fd, ret;
    struct sockaddr_un uaddr;
    // pause();
    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
    }
    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address Initialization....
    char path[100]="mypath1";
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    // unlink(argv[1]);
    strcpy(uaddr.sun_path, path);

    //Connect....
    ret=connect(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Connected....\n");
    if(pthread_create(&thread1, NULL, &ads, &msqid)!=0){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    while(1){
        char message[100];
        int k=read(usfd, message, sizeof(message));
        printf("Station : %s\n", message);
        printf("Waiting for fd....\n");
        fd=recv_fd(usfd);
        printf("Received fd....\n");
        shmptr->status3=1;
        char compartments[100];
        recv(fd, compartments, sizeof(compartments), 0);
        printf("Received Compartments : %s\n", compartments);
        sleep(1);
        kill(shmptr->pid1, SIGUSR1);
        shmptr->status3=0;
    }
    pthread_join(thread1, NULL);
    return 0;
}