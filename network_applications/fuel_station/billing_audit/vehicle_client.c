#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <pthread.h>
#include <signal.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <poll.h>
#include <sys/select.h>
#include <errno.h>
#include <fcntl.h>

#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/if_ether.h>
#include <net/ethernet.h>
#include <netinet/ether.h>

#include <time.h>

void* receive(void* args){
    int sfd=*(int *)args;
    while(1){
        char buff[100];
        int k=recv(sfd, buff, sizeof(buff), 0);
        buff[k]='\0';
        printf("\rReceived : %s\n", buff);
        sleep(2);
    }
}

void* sender(void* args){
    int sfd=*(int *)args;
    while(1){
        char buff[100];
        printf("\rEnter : ");
        scanf("%s", buff);
        int k=send(sfd, buff, strlen(buff)+1, 0);
    }
}

char text[100];
void* raw_message(void* args){
	
    struct sockaddr_in server_addr;
    int rsfd=socket(AF_INET, SOCK_RAW, 254);
    if (rsfd == -1){
       perror("socket");
       exit(EXIT_FAILURE);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.2");
    
    //Send a message to the receiver
    sendto(rsfd, text, strlen(text), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    return NULL;
}

int main(int argc, char **argv){
	//-------------------------------------------------------------------------------------------------
	//Basic data initialization
    int sfd, ret;
    struct sockaddr_in servaddr;
    ssize_t clilen=sizeof(servaddr);
    strcpy(text, argv[2]); //Copying the id
	//-------------------------------------------------------------------------------------------------
	//TCP connection establishment
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    servaddr.sin_family=AF_INET;
    if(strcmp(argv[1], "petrol")==0){ //Based on the input deciding the port
        servaddr.sin_port=htons(9000);
    } else if(strcmp(argv[1], "diesel")==0){
        servaddr.sin_port=htons(9001);
    } else if(strcmp(argv[1], "gas")==0){
        servaddr.sin_port=htons(9002);
    }
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
    
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("connected successfully\n");
    //-------------------------------------------------------------------------------------------------
	//Send the id of the vehicle
    send(sfd, argv[2], sizeof(argv[2]), 0);
    printf("ID Sent Successfully....\n");
    //-------------------------------------------------------------------------------------------------
	//Thread Initializations
    pthread_t sender_thread, receiver_thread, raw_thread;

    if(pthread_create(&receiver_thread, NULL, &receive, &sfd)==-1){ //Thread for receiving data through TCP connection
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    if(pthread_create(&sender_thread, NULL, &sender, &sfd)==-1){ //Thread for sending data through TCP connection
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    if(pthread_create(&raw_thread, NULL, &raw_message, NULL)==-1){ //Thread for sending the data through RAW SOCKET
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    //-------------------------------------------------------------------------------------------------
	//Thread Joining    
    pthread_join(receiver_thread, NULL);
    pthread_join(sender_thread, NULL);
    pthread_join(raw_thread, NULL);
    //-------------------------------------------------------------------------------------------------
	//End
    return 0;
}
