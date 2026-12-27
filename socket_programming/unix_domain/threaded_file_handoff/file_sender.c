#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/un.h>
#include <string.h>

int fd;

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



void* acceptmsg(void* args){
	int usfd = *(int *)args;
	int unsfd;
	while(1){
		unsfd=accept(usfd, NULL ,0);
        	send_fd(unsfd, fd);
        	printf("File Descriptor sent successfully....\n");
        	close(unsfd);
        }
}

int main(int argc, char** argv){// ./user1 mypath hlo.txt
    int usfd, ret, nsfd;
    struct sockaddr_un uaddr;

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
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    unlink(argv[1]);
    strcpy(uaddr.sun_path,argv[1]);
    
    //Binding....
    ret=bind(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    //Opening the fd
    fd=open(argv[2], O_RDONLY);

    //Listen....
    listen(usfd, 1);

	pthread_t thread;
	
	if(pthread_create(&thread, NULL, &acceptmsg, &usfd)==-1){
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}
	
	pthread_join(thread, NULL);

    //Accept
    /*
    while(1){
        nsfd=accept(usfd, NULL ,0);
        send_fd(nsfd, fd);
        printf("File Descriptor sent successfully....\n");
        close(nsfd);
    }
    */
}
