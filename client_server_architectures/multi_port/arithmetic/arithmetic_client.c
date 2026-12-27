#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv){
    int sfd, ret, port;
    struct sockaddr_in servaddr;

    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //ADDRESS INITIALIZATION OF IP AND PORT
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    sscanf(argv[2],"%d", &port);
    servaddr.sin_port=htons(port);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECT TO THE SERVER....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");

    //SERVICE REDIRECTION....
    printf("Enter the service that you want : ");
    char service[20];
    scanf("%s", service);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE INPUT....
    int arr[5]={1, 2, 3, 4, 5};
    char sbuff[100]="";
    for(int i=0; i<5; i++){
        char nums[20];
        sprintf(nums, "%d\n", arr[i]);
        strcat(sbuff, nums);
    }
    printf("Data sent to service :\n%s", sbuff);
    send(sfd, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER....
    char rbuff[100]="";
    recv(sfd, rbuff, sizeof(rbuff), 0);
    printf("Server : %s", rbuff);
    return 0;
}