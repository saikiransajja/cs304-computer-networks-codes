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

struct shmem{
    char buff[100];
    pid_t pid;
};

struct shmem* shmdata;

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
        printf("Sending Order to Delivery Boy...\n");
    }
}

int main(){
    //Signal Definition....
    key_t key; pid_t pid=getpid();
    key=ftok("shm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0666);
    shmdata = (struct shmem*)shmat(shmid, NULL, 0);
    shmdata->pid=pid;
    signal(SIGUSR1, handler);

    int count=1, connected=0;
    int sfd, nsfd[count], port=4000, ret;
    int usfd, unsfd;
    struct sockaddr_un uaddr;
    struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    //UNIX Domain Sockets....
    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    //Address reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address initialization....
    char path[100]="hostpath";
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    unlink(path);
    strcpy(uaddr.sun_path,path);
    
    //Binding....
    ret=bind(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    //Listening....
    listen(usfd, 3);

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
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
        ret=bind(sfd, (struct sockaddr*)&servaddr[i], sizeof(servaddr[i]));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        // printf("Binding....\n");
        //LISTEN....
        ret=listen(sfd, 5);//Listen to at max 5 clients
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        // printf("Listening....\n");
        //POLL INITIALIZATION
        pfds[i].fd=sfd;
        pfds[i].events=POLLIN;
    }
    printf("Binded and listening successfully....\n");

    //COMPILING SERVICES....
    system("gcc waiter_1.c -o w1");
    system("gcc waiter_2.c -o w2");
    system("gcc waiter_3.c -o w3");
    printf("Compiled services....\n");

    //POLLING....
    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    nsfd[i]=accept(sfd, (struct sockaddr*)&cliaddr[i], &clilen);
                    if(nsfd[i]<0){
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    char ip[INET_ADDRSTRLEN];
                    if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                        perror("inet_pton");
                        exit(EXIT_FAILURE);
                    }

                    printf("Connected to client-%d IP Address : %s Port Address : %d\n",i+1, ip, htons(cliaddr[i].sin_port));
                    printf("Clients connected : %d\n", ++connected);

                    int combono;
                    int money;
                    char msg[1000];
                    int k=recv(nsfd[i], msg, sizeof(msg), 0);
                    msg[k]='\0';
                    sscanf(msg, "%d %d", &combono, &money);
                    printf("Received : %s\n", msg);
                    int c=0;
                    c=fork();
                    if(c<0){//ERROR
                        perror("fork");
                        exit(EXIT_FAILURE);
                    }
                    else if(c>0){//PARENT
                        pause();
                        unsfd=accept(usfd, NULL ,0);
                        send_fd(unsfd, nsfd[i]);
                    }
                    else if(c==0){//CHILD
                        printf("Hey..\n");
                        // close(sfd);
                        // dup2(nsfd[i], 1);
                        dup2(nsfd[i], 0);
                        char service[20];
                        // recv(nsfd[i], service, sizeof(service), 0);
                        // printf("%s", service);
                        if(combono==1){
                            printf("Executing Waiter 1....\n");
                            char* args[]={"./w1", NULL};
                            execvp(args[0], args);
                        }
                        else if(combono==2){
                            printf("Executing Waiter 2....\n");
                            char* args[]={"./w2", NULL};
                            execvp(args[0], args);
                        }
                        else if(combono==3){
                            printf("Executing Waiter 3....\n");
                            char* args[]={"./w3", NULL};
                            execvp(args[0], args);
                        }
                    }
                }
            }
        }
    }
}