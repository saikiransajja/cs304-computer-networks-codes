#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>

void handler(int signo){
    printf("Got a signal from P4\n");
}

int main(){
    int count=3, connected=0;
    int sfd, nsfd[count], port=4000, ret;
    struct sockaddr_in servaddr[count], cliaddr[count], coservaddr;
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];

    //COMPILING SERVICES....
    system("gcc greeting_service.c -o E");
    system("gcc echo_service.c -o E1");

    //Signal P4
    signal(SIGUSR1, handler);

    //Popen P3...
    FILE* fp1=popen("./E", "r");
    int fd=fileno(fp1);

    //FIFO P2
    char *myfifo = "saisfifo";
    mkfifo(myfifo, 0666);
    // int ffd=open(myfifo, O_RDONLY);

    //P1
    int pfd1;


    //Pipe...
    int pfd, pp[2];
    pipe(pp);

    printf("Compiled services....\n");
    char* args[]={"", NULL};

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
        servaddr[i].sin_port=htons(port+i+1);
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
    pfds[3].fd=fd;
    pfds[3].events=POLLIN;

    pfds[4].fd=pfd;
    pfds[4].events=POLLIN;

    pfds[5].fd=pfd1;
    pfds[5].events=POLLIN;

    printf("Listening and binded successfully....\n");
    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count+3; i++){
                if(pfds[i].revents&POLLIN){
                    if(i==5){
                        int c=0;
                        c=fork();
                        int pp[2];
                        pipe(pp);
                        if(c==0){
                            dup2(pfds[i].fd, 1);
                            dup2(pfds[i].fd,0);
                            system("gcc pipe_producer.c -o p1");
                            char *args[]={"./p1", NULL};
                            execvp(args[0], args );
                        }
                    }
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    nsfd[i]=accept(pfds[i].fd, (struct sockaddr*)&cliaddr[i], &clilen);
                    if(nsfd<0){
                    //     perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    char ip[INET_ADDRSTRLEN];
                    if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                        perror("inet_ntop");
                        exit(EXIT_FAILURE);
                    }

                    printf("Connected to client-%d IP Address : %s Port Address : %d\n",i+1, ip, htons(cliaddr[i].sin_port));
                    printf("Clients connected : %d\n", ++connected);
                    int c=0;
                    c=fork();
                    if(c<0){//ERROR
                        perror("fork");
                        exit(EXIT_FAILURE);
                    }
                    else if(c>0){//PARENT
                        close(nsfd[i]);
                    }
                    else if(c==0){//CHILD
                        printf("Hey..\n");
                        close(pfds[i].fd);
                        dup2(nsfd[i], 1);
                        dup2(nsfd[i], 0);
                        char service[20];
                        recv(nsfd[i], service, sizeof(service), 0);
                        // printf("%s", service);
                        if(strcmp(service, "c1")==0){
                            char* args[]={"./E1", NULL};
                            execvp(args[0], args);
                        }
                        else if(strcmp(service, "c2")==0){
                            char* args[]={"./E", NULL};
                            execvp(args[0], args);
                        }
                    }
                }
            }
        }
    }
}