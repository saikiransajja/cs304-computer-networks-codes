#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#define PORT 4239

struct cli_data{
    struct sockaddr_in cliaddr;
    int servno;
    int status;
};

struct service_stat{
    int sfd;
    int status;
};

void notify_yes(int sfd, struct cli_data clients[], int n, int servno){
    for(int i=0; i<n; i++){
        if(clients[i].status==1&&clients[i].servno==servno){
            char message[100];
            sprintf(message, "The service no : %d is available right now...", servno);
            sendto(sfd, message, strlen(message)+1, 0, (struct sockaddr*)&clients[i].cliaddr, sizeof(clients[i].cliaddr));
        }
    }
}

void notify_no(int sfd, struct cli_data clients, int servno){
    char message[100];
    sprintf(message, "The service no : %d is not available right now...We will update you if it is available", servno);
    sendto(sfd, message, strlen(message)+1, 0, (struct sockaddr*)&clients.cliaddr, sizeof(clients.cliaddr));
}
int nsfd;

int main(){
    int count=3;
    int clsfd, sfds[count], ret; 
    struct sockaddr_in servaddr, servaddr2,  cliaddrtemp;
    struct cli_data clients[10];
    struct service_stat services[3];
    struct pollfd pfds[3];
    socklen_t clilen=sizeof(cliaddrtemp);

    system("gcc sum_service.c -o s1");
    system("gcc minimum_service.c -o s2");
    system("gcc maximum_service.c -o s3");
    printf("Compiled services....\n");

    //Socket...
    clsfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(clsfd<0){
        perror("socket hlo");
        exit(EXIT_FAILURE);
    }

    //Port and Address reusability
    int optval = 1;
    setsockopt(clsfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Initializing addresses...
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(PORT);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    //Binding the socket....
    ret=bind(clsfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    for(int i=0; i<3; i++){
        pfds[i].fd=sfds[i];
        pfds[i].events=POLLIN;
    }

    int l=0;
    while(1){
        if(l==10){
            printf("Total clients reached max limit...\n");
            return 0;
        }
        char service[20];
        ret=recvfrom(clsfd, service, sizeof(service), 0, (struct sockaddr*)&cliaddrtemp, &clilen);
        if(ret<0){
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }
        printf("Client connected : %d\n", l+1);
        char servicename[10];
        int serviceno;
        printf("%s\n", service);
        //extract the service name and service no from the received message
        sscanf(service, "%d %s", &serviceno, servicename);
        
        //Add the clients to the clients array
        clients[l].cliaddr=cliaddrtemp;
        clients[l].status=0;
        clients[l++].servno=serviceno;


        char message[100];
        sprintf(message, "The service no : %d is available right now...", serviceno);
        sendto(clsfd, message, strlen(message)+1, 0, (struct sockaddr*)&clients[l-1].cliaddr, sizeof(clients[l-1].cliaddr));


        //Notify client
        // if(services[serviceno].status==0){
        //     notify_no(clsfd, clients[l], serviceno);
        // }


        //Update service available
        services[serviceno].status=1;

        //Notify previously requested clients
        // notify_yes(clsfd, clients, 10, serviceno);

        //Update current client status to 1
        clients[l].status=1;
        //Make socket bind listen and accept
        sfds[serviceno]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfds[serviceno]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }
        ret=bind(sfds[serviceno], (struct sockaddr*)&servaddr, sizeof(servaddr));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        ret=listen(sfds[serviceno], 10);
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        services[serviceno].sfd=sfds[serviceno];
        pfds[serviceno].fd=sfds[serviceno];
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(services[i].status==1){
                    nsfd=accept(pfds[i].fd, (struct sockaddr*)&cliaddrtemp, &clilen);
                    if(nsfd<0){
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    printf("Accepted");
                    int c=0;
                    c=fork();
                    if(c==0){
                        close(pfds[i].fd);
                        printf("Hey...\n");
                        dup2(nsfd, 1);
                        dup2(nsfd, 0);
                        char *args[]={servicename, NULL};
                        execvp(args[0], args);
                    }
                }
                
            }
        }
    }
}