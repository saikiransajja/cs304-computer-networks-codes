#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/un.h>
#include <signal.h>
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
    //Message Queue Definition....
    struct msg_hdr msg;
    key_t key1;
    key1=ftok("msgq", 65);
    int msqid=msgget(key1,IPC_CREAT|0644);  //opened msg queue with key

    //Signal Definition....
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr = (struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid1=pid;
    shmptr->status1=0;
    shmptr->status2=0;
    shmptr->status3=0;
    signal(SIGUSR1, handler);

    int count=1, connected=0;
    int sfd[count], nsfd[count], port=4000, ret;
    int usfd[count], unsfd[count];
    struct sockaddr_un uaddr;
    struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    //UNIX Domain Sockets....
    //Socket....
    for(int i=0; i<count; i++){
        usfd[i]=socket(AF_UNIX, SOCK_STREAM, 0);
        if(usfd<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }
        
        //Address reusability....
        int optval = 1;
        setsockopt(usfd[i], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

        //Address initialization....
        char path[100]="mypath";
        char pathfin[105];
        sprintf(pathfin, "%s%d", path, i+1);
        memset(&uaddr, 0, sizeof(uaddr));
        uaddr.sun_family=AF_UNIX;
        unlink(pathfin);
        strcpy(uaddr.sun_path,pathfin);
        
        //Binding....
        ret=bind(usfd[i], (struct sockaddr*)&uaddr, sizeof(uaddr));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }

        //Listening....
        listen(usfd[i], 3);
    }

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd[i]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfd<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

        //ADDRESS INITIALIZATION
        //My assumptions : PORT 1 : 4001 | PORT 2 : 4002 | PORT 3 : 4003
        //My assumptions : IP : INADDR_ANY
        servaddr[i].sin_family=AF_INET;
        servaddr[i].sin_port=htons(port+i);
        servaddr[i].sin_addr.s_addr=htonl(INADDR_ANY);

        //BINDING....
        ret=bind(sfd[i], (struct sockaddr*)&servaddr[i], sizeof(servaddr[i]));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        // printf("Binding....\n");
        //LISTEN....
        ret=listen(sfd[i], 5);//Listen to at max 5 clients
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        // printf("Listening....\n");
        //POLL INITIALIZATION
        pfds[i].fd=sfd[i];
        pfds[i].events=POLLIN;
    }
    printf("Binded and listening successfully....\n");

    for(int j=0; j<count; j++){
        if(j==0&&shmptr->status1==0){
            unsfd[j]=accept(usfd[j], NULL, 0);
            break;
        }
        else if(j==1&&shmptr->status2==0){
            unsfd[j]=accept(usfd[j], NULL, 0);
            // break;
        }
        else if(j==2&&shmptr->status3==0){
            unsfd[j]=accept(usfd[j], NULL, 0);
            // break;
        }
    }
    //POLLING....
    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    // kill
                    if(shmptr->status1==0||shmptr->status2==0||shmptr->status3==0){
                        printf("Going to accept clients....\n");
                        nsfd[i]=accept(pfds[i].fd, (struct sockaddr*)&cliaddr[i], &clilen);
                        if(nsfd[i]<0){
                            perror("accept");
                            exit(EXIT_FAILURE);
                        }
                        char ip[INET_ADDRSTRLEN];
                        if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                            perror("inet_pton");
                            exit(EXIT_FAILURE);
                        }

                        printf("Connected to Train-%d IP Address : %s Port Address : %d\n",i+1, ip, htons(cliaddr[i].sin_port));
                        printf("Clients connected : %d\n", ++connected);

                        char trainname[100];
                        sprintf(trainname, "train-%d", i+1);

                        char message[100];
                        sprintf(message, "%s has arrived", trainname);
                        shmptr = (struct memory*)shmat(shmid, NULL, 0);
                        //Send to platform train status
                        for(int j=0; j<count; j++){
                            if(j==0&&shmptr->status1==0){
                                write(unsfd[j], message, strlen(message)+1);
                                printf("Sent message to Platform 1....\n");
                                break;
                            }
                            else if(j==1&&shmptr->status2==0){
                                write(unsfd[j], message, strlen(message)+1);
                                printf("Sent message to Platform 2....\n");
                                // break;
                            }
                            else if(j==2&&shmptr->status3==0){
                                write(unsfd[j], message, strlen(message)+1);
                                printf("Sent message to Platform 3....\n");
                                // break;
                            }
                        }
                        printf("UDS Connenctions accepted from platforms....\n");
                            printf("Status of platform1 : %d\n", shmptr->status1);
                            for(int j=0; j<count; j++){
                                if(j==0&&shmptr->status1==0){
                                    printf("Sent fd to Platform 1....\n");
                                    send_fd(unsfd[j], nsfd[i]);
                                    printf("Sent fd to Platform 1....\n");
                                    break;
                                }
                                else if(j==1&&shmptr->status2==0){
                                    send_fd(unsfd[j], nsfd[i]);
                                    printf("Sent fd to Platform 2....\n");
                                    break;
                                }
                                else if(j==2&&shmptr->status3==0){
                                    send_fd(unsfd[j], nsfd[i]);
                                    printf("Sent fd to Platform 3....\n");
                                    break;
                                }
                                
                            }
                            printf("Waiting for the train to leave....\n");
                            char data[100]="Enter your compartments";
                            send(nsfd[i], data, strlen(data)+1, 0);
                            pause();
                        
                            printf("Hey..\n");
                    }
                }
            }
        }
    }
}