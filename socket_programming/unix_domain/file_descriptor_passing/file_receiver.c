#include <time.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/select.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/un.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/if_ether.h>
#include <net/ethernet.h>
// #include <netinet/ether.h>
#include <netinet/udp.h>
#include <sys/ipc.h>
#include <sys/msg.h>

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

int main(){
    int usfd, unsfd, fd, ret;
    struct sockaddr_un uaddr;

    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
    }

    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address Initialization....
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    // unlink(argv[1]);
    strcpy(uaddr.sun_path, "mypath1");

    //Connect....
    ret=connect(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully...\n");

    //Receive the fd....
    fd=recv_fd(usfd);
    printf("Received fd successfully....\n");

    char buff[100];
    int k=read(fd, buff, sizeof(buff));
    buff[k]='\0';
    printf("Data in the fd : %s", buff);
}