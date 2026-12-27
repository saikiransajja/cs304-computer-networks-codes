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
#define PORT 7855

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
        printf("Notified by SC\n");
        exit(0);
    }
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
    data->pid=getpid();
    data->x=10;
    data->y=10;
    data->y=10;
    data->v1_amount=0;
    data->v2_amount=0;
    data->v3_amount=0;
    data->count=0;
    signal(SIGUSR1, handler);
//------------------------------------------------------
    int usfd;
    struct sockaddr_un uaddr;
    int count=3, connected=0;
    int sfd[3], nsfd, port=7855, ret;
    struct sockaddr_in servaddr[3], cliaddr[3];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &opt, sizeof(opt));

    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    unlink("uds");
    strcpy(uaddr.sun_path,"uds");

    ret=bind(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(usfd, 10);

    int unsfd1, unsfd2, unsfd3;
    unsfd1=accept(usfd, NULL, 0);
    printf("Accepted UDS connection for B1\n");
    unsfd2=accept(usfd, NULL, 0);
    printf("Accepted UDS connection for B2\n");
    unsfd3=accept(usfd, NULL, 0);
    printf("Accepted UDS connection for SC\n");
//------------------------------------------------------
    for(int i=0; i<count; i++){
        sfd[i]=socket(AF_INET, SOCK_STREAM, 0);
        if(sfd[i]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }
        opt=1;
        setsockopt(sfd[i], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &opt, sizeof(opt));

        servaddr[i].sin_family=AF_INET;
        servaddr[i].sin_port=htons(PORT+i);
        servaddr[i].sin_addr.s_addr=htonl(INADDR_ANY);

        ret=bind(sfd[i], (struct sockaddr*)&servaddr[i], sizeof(servaddr[i]));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        ret=listen(sfd[i], 5);
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        pfds[i].fd=sfd[i];
        pfds[i].events=POLLIN;
    }

    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    nsfd=accept(sfd[i], (struct sockaddr*)&cliaddr[i], &clilen);
                    // if(nsfd<0){
                    //     perror("accept");
                    //     exit(EXIT_FAILURE);
                    // }
                    char ip[INET_ADDRSTRLEN];
                    if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                        perror("inet_pton");
                        exit(EXIT_FAILURE);
                    }

                    printf("Connected to client-%d IP Address : %s Port Address : %d\n",i+1, ip, htons(cliaddr[i].sin_port));
                    printf("Clients connected : %d\n", ++connected);
                    data->count=connected;
                    char fueltype, msg[100];
                    recv(nsfd, msg, sizeof(msg), 0);
                    sscanf(msg, "%s", &fueltype);
                    printf("Fuel type : %c\n", fueltype);

                    int fuelamount;
                    bzero(msg, sizeof(msg));
                    recv(nsfd, msg, sizeof(msg), 0);
                    sscanf(msg, "%d", &fuelamount);
                    printf("Fuel amount requested : %d\n", fuelamount);
                    int gg=0;
                    switch (fueltype)
                    {
                    case 'p':
                        if(data->x>=fuelamount){
                            data->x-=fuelamount;
                            gg=fuelamount;
                            char message[100]="petrol filled";
                            int k=send(nsfd, message, strlen(message)+1, 0);
                            if(k<0){
                                perror("send");
                                exit(EXIT_FAILURE);
                            }
                            printf("Fuel filled message sent\n");
                        }
                        else{
                            char message[100]="fuel not availaable";
                            send(nsfd, message, strlen(message)+1, 0);
                            printf("Insufficient fuel message sent\n");
                        }
                        break;
                    case 'd':
                        if(data->y>=fuelamount){
                            data->y-=fuelamount;
                            gg=fuelamount;
                            char message[100]="diesel filled";
                            send(nsfd, message, strlen(message)+1, 0);
                            printf("Fuel filled message sent\n");
                        }
                        else{
                            char message[100]="fuel not availaable";
                            send(nsfd, message, strlen(message)+1, 0);
                            printf("Insufficient fuel message sent\n");
                        }
                        break;
                    case 'g':
                        if(data->z>=fuelamount){
                            data->z-=fuelamount;
                            gg=fuelamount;
                            char message[100]="gas filled";
                            send(nsfd, message, strlen(message)+1, 0);
                            printf("Fuel filled message sent\n");
                        }
                        else{
                            char message[100]="fuel not availaable";
                            send(nsfd, message, strlen(message)+1, 0);
                            printf("Insufficient fuel message sent\n");
                        }
                        break;
                    default:
                        send(nsfd, "Invalid fuel type", strlen("Invalid fuel type")+1, 0);
                        printf("Invalid fuel type message sent\n");
                        break;
                    }
                    sleep(1);
                    char temp[100]="hey1";
                    send(nsfd, temp, strlen(temp)+1, 0);
                    if(gg>0){
                        if(connected%2==1){
                            data->fuel_amount=gg;
                            send_fd(unsfd1, nsfd);
                        }
                        else if(connected%2==0){
                            send_fd(unsfd2, nsfd);
                        }
                        send_fd(unsfd3, nsfd);
                    }
                    
                }
            }
        }
    }

}
