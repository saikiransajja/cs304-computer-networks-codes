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
        printf("Train Left....\n");
    }
}

int main(){
    int count=3, ret;
    struct sockaddr_un uaddr;
    int usfd[count], unsfd[count];

    char *paths[3] = {"mypath1", "mypath2", "mypath3"};

    //UNIX Domain Sockets....
    for(int i=0; i<count; i++){
        //Socket....
        usfd[i]=socket(AF_UNIX, SOCK_STREAM, 0);
        if(usfd<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

        //Address reusability....
        int optval = 1;
        setsockopt(usfd[i], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

        //Address initialization....
        memset(&uaddr, 0, sizeof(uaddr));
        uaddr.sun_family=AF_UNIX;
        unlink(paths[i]);
        strcpy(uaddr.sun_path,paths[i]);

        //Binding....
        ret=bind(usfd[i], (struct sockaddr*)&uaddr, sizeof(uaddr));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }

        //Listening....
        listen(usfd[i], 3);
    }


    unsfd[0]=accept(usfd[0], NULL, 0);
    printf("Accepted....\n");



    int fd;
    fd=open("hlo.txt", O_RDONLY);

    send_fd(unsfd[0], fd);
    printf("File Descriptor sent successfully....\n");
    close(unsfd[0]);


}