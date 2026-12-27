#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char** argv){
    int sfd, ret;
    struct sockaddr_in servaddr;

    //SOCKET.....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //INITIALIZING THE IP AND PORT ADDRESSES....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9877);
    ret=inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if(ret==0){
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    //CONNECTING TO THE SERVER....
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected Successfully...\n");

    //SERVICE REDIRECTION STARTS....
    char service[10];
    printf("Type your service : ");
    scanf("%s", service);
    send(sfd, service, strlen(service)+1, 0);

    //SERVICE RELATED DATA TRANSFER
    // int arr[5]={7, 6, 34, 2, 9};
    char sbuff[100];
    // for(int i=0; i<5; i++){
    //     char nums[20];
    //     sprintf(nums, "%d\n", arr[i]);
    //     strcat(sbuff, nums);
    // }
    printf("Enter the number : ");
    scanf("%s", sbuff);
    printf("Message sent to the server: %s\n", sbuff);
    send(sfd, sbuff, strlen(sbuff)+1, 0);

    //SERVICE PROVIDED BY THE SERVER
    char rbuff[100];
    recv(sfd, rbuff, sizeof(rbuff), 0);
    printf("Server : %s", rbuff);
    return 0;
}