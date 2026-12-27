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
#include <netinet/ether.h>
#include <netinet/udp.h>
#include <sys/ipc.h>
#include <poll.h>
#include <signal.h>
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
		printf("Permission granted to pass fd\n");
	}
}

struct memory{
    char buff[100];
    pid_t pid1, pid2, pid3, pid4;
    int status1, status2, status3;
};

struct memory* shmptr;

void* broadcast(void* args){
	struct sockaddr_in server_addr;
	int rsfd=*(int*)args;
	//Socket....
    rsfd=socket(AF_INET, SOCK_RAW, 254);
    if (rsfd == -1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    //Reuse, IP header include
    //int hdrincl = 1;
    //setsockopt(rsfd, IPPROTO_IP, IP_HDRINCL, &hdrincl, sizeof(int));
    
    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.2");
    
    // Send a message to the receiver
    char message[] = "Hello";
    sendto(rsfd, message, strlen(message), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    
    pthread_exit((void*)(intptr_t)rsfd);
}

int main(){
    int usfd, unsfd, rsfd, ret, usfd2;
    struct sockaddr_un uaddr;
    
    //Signal Definition....
    key_t key; pid_t pid=getpid();
    key=ftok("saisshm", 65);
    int shmid=shmget(key, 1024, IPC_CREAT|0644);
    shmptr = (struct memory*)shmat(shmid, NULL, 0);
    shmptr->pid2=pid;
    shmptr->status1=0;
    shmptr->status2=0;
    shmptr->status3=0;
    signal(SIGUSR1, handler);

	//Receive FD
	//------------------------------------------------------------------------------------------------------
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
    rsfd=recv_fd(usfd);
    printf("Received fd successfully....\n");
    
    //------------------------------------------------------------------------------------------------------------------------------
	//send message to the e1 saying to connect to it
	struct sockaddr_in server_addr;
	// Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.2");
    
    // Send a message to the receiver
    char message[] = "7010";
    sendto(rsfd, message, strlen(message), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
	
	//-----------------------------------------------------------------------------------------------------------------------------
	int sfd[3], nsfd, port=7010, connected=0;
	int count=3;
	struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd[i]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfd[i]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

        //ADDRESS INITIALIZATION
        //My assumptions : PORT 1 : 9000 | PORT 2 : 9001 | PORT 3 : 9002
        //My assumptions : IP : INADDR_ANY
        servaddr[i].sin_family=AF_INET;
        servaddr[i].sin_port=htons(port+i);
        servaddr[i].sin_addr.s_addr=htonl(INADDR_ANY);


		//Setting port and address reusability
    	int optval = 1;
    	setsockopt(sfd[i], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));
		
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
    
    //while(1){
    	// nsfd=accept(sfd[0], (struct sockaddr*)&cliaddr[0], &clilen);
    	// if(nsfd<0){
        // 	perror("accept");
        // 	exit(EXIT_FAILURE);
    	// }
    	// printf("Accepted...\n");
    	//kill(shmptr->pid1, SIGUSR1);
    	//pause();
    	//usfd2=recv_fd(usfd);
    	//printf("Received fd\n");
    //}
    //POLLING....
    while(1){
        ret=poll(pfds, count, 10);
        if(ret<0){
        	//perror("poll");
        	exit(EXIT_FAILURE);
        }
        for(int i=0; i<count; i++){
        	if(pfds[i].revents&POLLIN){
                //ACCEPT CONNECTIONS FROM CLIENTS....
                nsfd=accept(sfd[i], (struct sockaddr*)&cliaddr[i], &clilen);
                if(nsfd<0){
                	perror("accept");
                 	exit(EXIT_FAILURE);
                }
               	printf("Connected to client-%d port : %d IP Address : %s Port Address : %d\n",i+1, 9000+i, inet_ntoa(cliaddr[i].sin_addr), htons(cliaddr[i].sin_port));
                printf("Clients connected : %d\n", ++connected);
                int c=0;
                c=fork();
                if(c<0){//ERROR
                   	perror("fork");
                    exit(EXIT_FAILURE);
               	}
                else if(c>0){//PARENT
                   	close(nsfd);
                }
                else if(c==0){//CHILD
                	printf("Hey..\n");
                	kill(shmptr->pid1, SIGUSR1);
                	pause();
                	//usfd2=recvfd(usfd);
                }
            }
        }
    }
}
