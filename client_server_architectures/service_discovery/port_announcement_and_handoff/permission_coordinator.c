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
#include <sys/msg.h>

int usfd[3], unsfd[3];

struct msg_hdr  //msg queue structure
{
	long type;
	char data[100];
};

struct memory{
    char buff[100];
    pid_t pid1, pid2, pid3, pid4;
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
        printf("Permission request....\n");
    }
}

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

void* udsaccept(void* args){
	int k=*(int*)args;
	unsfd[k]=accept(usfd[k], NULL, 0);
	return NULL;
}

int main(){
    int count=3, ret;
    struct sockaddr_un uaddr;
    struct sockaddr_in server_addr;
    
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

	//Accept
	printf("Accepting...\n");
	//pthread_t udsthread[3];
	//for(int i=0; i<1; i++){
	//	if(pthread_create(&udsthread[i], NULL, &udsaccept, &i)==-1){
	//		perror("pthread_create");
	//		exit(EXIT_FAILURE);
	//	}
	//}
	unsfd[0]=accept(usfd[0], NULL, 0);
    printf("Accepted....\n");
//---------------------------------------------------------------------------------------------------------------------------------------------------

    int fd;
    fd=open("hlo.txt", O_RDONLY);
    
    int rsfd=socket(AF_INET, SOCK_RAW, 254);
    if (rsfd == -1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    //void* val;
    //pthread_t thread;
    //ret=pthread_create(&thread, NULL, &broadcast, &rsfd);
    //if(ret==-1){
    //	perror("pthread_create");
    //	exit(EXIT_FAILURE);
    //}
    
    //pthread_join(thread, &val);
    //rsfd=(int)(intptr_t)(val);
    
    //Socket....
    //int rsfd=socket(AF_INET, SOCK_RAW, 254);
    //if (rsfd == -1)
    //{
    //    perror("socket");
    //    exit(EXIT_FAILURE);
    //}
    
    //Reuse, IP header include
    //int hdrincl = 1;
    //setsockopt(rsfd, IPPROTO_IP, IP_HDRINCL, &hdrincl, sizeof(int));
    //{
    //    perror("setsockopt");
    //    return 1;
    //}
    
    // Configure server address
    //server_addr.sin_family = AF_INET;
    //server_addr.sin_port = htons(8080);
    //server_addr.sin_addr.s_addr = inet_addr("127.0.0.2");
    
    // Send a message to the receiver
    //char message[] = "Hello";
    //sendto(rsfd, message, strlen(message), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    //close(rsfd);
    
//----------------------------------------------------------------------------------------------------------------------------------------------------

    send_fd(unsfd[0], rsfd);
    printf("File Descriptor sent successfully....\n");
    close(unsfd[0]);
    
//----------------------------------------------------------------------------------------------------------------------------------------
	//Give permission when asked for it
	//send_fd(unsfd[0], unsfd[1]);
	pause();
	kill(shmptr->pid2, SIGUSR1);
	printf("Granted permission...\n");
}
