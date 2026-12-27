#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#define PORT 4238

struct cli_data{
    struct sockaddr_in cliaddr;
    int servno;
    int status;
};

struct service_stat{
    int sfd;
    int status;
};

int nsfd;

int main(){
    const int count=2;
    int clsfd, sfds[count], ret; 
    struct sockaddr_in servaddr, coservaddr[count], cliaddrtemp;
    struct cli_data client[10];
    struct service_stat services[1];
    struct pollfd pfds[1];
    int status[count]={0};
    int port_status[1024]={0};
    socklen_t clilen=sizeof(cliaddrtemp);

    //Port and Address reusability
    int optval = 1;
    setsockopt(clsfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Socket...
    clsfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(clsfd<0){
        perror("socket hlo");
        exit(EXIT_FAILURE);
    }

    //Initializing addresses...
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(PORT);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    //Binding the socket....
    ret=bind(clsfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind connection less");
        exit(EXIT_FAILURE);
    }
    int l=0;
    while(1){
        
        //Reinitialize/.......
        /*------------------>CONNECTIONLESS PART----------------------->*/
            char service[20];
            ret=recvfrom(clsfd, service, sizeof(service), 0, (struct sockaddr*)&cliaddrtemp, &clilen);
            if(ret<0){
                perror("recvfrom");
                exit(EXIT_FAILURE);
            }
            printf("Client connected : %d\n", (l+1));
        /*------------->GETTING PORT AND SERVICE DETAILS--------------->*/
            char sname[10]; int sno; int pno;
            sscanf(service, "%d %s %d", &pno, sname, &sno);
            printf("Service no : %d\n", sno);
            printf("Port no : %d\n", pno);
            printf("Service : %s\n", sname);
        /*--------------------------------------------------------------*/
            client[l].cliaddr=cliaddrtemp;
            client[l].servno=sno;
            client[l].status=0;
            // if(status[sno]==0){
                char msg[100]="Service not yet available, and will be created";
                sendto(clsfd, msg, sizeof(msg), 0, (struct sockaddr*)&client[l].cliaddr, sizeof(client[l].cliaddr));
            // }
            client[l].status=1;
            status[sno]=1;
        /*-------------SOCKET INITIALIZATION AND CONNECTION-------------*/
            optval = 1;
            setsockopt(sfds[sno], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));
            sfds[sno]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if(sfds[sno]<0){
                perror("socket");
                exit(EXIT_FAILURE);
            }
            status[l]=0;
            coservaddr[sno].sin_family=AF_INET;
            coservaddr[sno].sin_port=htons(pno);
            coservaddr[sno].sin_addr.s_addr=htonl(INADDR_ANY);

            ret=bind(sfds[sno], (struct sockaddr*)&coservaddr[sno], sizeof(coservaddr[sno]));
            if(ret<0){
                perror("bind");
                exit(EXIT_FAILURE);
            }

            ret=listen(sfds[sno], 10);
            if(ret<0){
                perror("listen");
                exit(EXIT_FAILURE);
            }
            pfds[sno].fd=sfds[sno];
            pfds[sno].events=POLLIN;
            l++;
        /*--------------------------------------------------------------*/
            ret=poll(pfds, count, 10);
            if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    printf("Status of %d : %d\n", i+1, status[i]);
                    if(status[i]==1){//Only if the socket for service i is prepared
                        nsfd=accept(pfds[i].fd, (struct sockaddr*)&cliaddrtemp, &clilen);
                        if(nsfd<0){
                            perror("accept");
                            exit(EXIT_FAILURE);
                        }
                        printf("Accepted %d\n", i+1);
                        int c=0;
                        c=fork();
                        if(c>0){
                            printf("Greetings....\n");
                        }
                        else if(c==0){
                            close(pfds[i].fd);
                            printf("Hey...\n");
                            char message[20]="Hello";
                            send(nsfd, message, sizeof(message), 0);
                        }
                    }
                }
            }
        }
    }
}