#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
// #include <netinet/ether.h>
#include <net/ethernet.h>
#include <poll.h>
#include <sys/select.h>
#include <sys/un.h>
#include <netinet/udp.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <signal.h>
#include <fcntl.h>

//The shared memory related to the fuel levels left in the dispenser
struct bill_book{
    int x, y, z;
    pid_t pid;
    int v1_amount;
    int v2_amount;
    int v3_amount;
    int count;
    int fuel_amount;
};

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
//------------------------------------------------------
    key_t key;
    int shmid;
    key=ftok("mysharedmemory", 65);
    shmid=shmget(key, 1024, IPC_CREAT|0666);
    if(shmid<0){
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    struct bill_book* data = (struct bill_book*)shmat(shmid, (void*)(0), 0);
//------------------------------------------------------
    int usfd, nsfd, val;
    struct sockaddr_un uaddr;
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));
    //Address Initialization....
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    // unlink(argv[1]);
    strcpy(uaddr.sun_path, "uds");
    //Connect....
    val=connect(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(val<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully....\n");
//------------------------------------------------------
    while(1){
        nsfd=recv_fd(usfd);
        int fuelamount=data->fuel_amount;
        printf("fuel amount : %d\n", fuelamount);

        int total=fuelamount*150;
        char msg[100];
        sprintf(msg, "%d", total);
        send(nsfd, msg, sizeof(msg), 0);
        printf("Billed\n");

        switch (data->count)
        {
        case 1:
            data->v1_amount=total;
            printf("The bill book not updated\n");
            break;
        case 2:
            data->v2_amount=total;
            printf("The bill book not updated\n");
            break;
        case 3:
            data->v3_amount=total;
            printf("The bill book not updated\n");
            break;
        default:
            break;
        }
    }
    
}
