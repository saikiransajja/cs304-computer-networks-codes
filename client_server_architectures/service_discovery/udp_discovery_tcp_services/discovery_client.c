#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(){
    int clsfd, sfd, ret;
    struct sockaddr_in servaddr;

    //Socket....
    clsfd=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(clsfd<0||sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    //Initialization of server address....
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(4239);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
    // servaddr.sin_addr.s_addr=htonl(INADDR_ANY);


    //Sending message to server....
    char sendd[]="1 ./s1";
    ret=sendto(clsfd, sendd, strlen(sendd)+1, 0, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    //Receiving message from server....
    char rec[100];
    socklen_t servlen=sizeof(servaddr);
    ret=recvfrom(clsfd, rec, sizeof(rec), 0, (struct sockaddr*)&servaddr, &servlen);
    printf("Server : %s", rec);

    //SERVICE REDIRECTION....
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