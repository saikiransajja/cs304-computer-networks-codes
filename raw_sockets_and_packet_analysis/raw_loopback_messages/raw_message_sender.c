#include<time.h>
#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<string.h>
#include<sys/select.h>
#include<pthread.h>
#include<signal.h>
#include<stdlib.h>
#include<fcntl.h>
#include<sys/shm.h>
#include<unistd.h>
#include<sys/un.h>
#include<netinet/ip.h>
#include<arpa/inet.h>
#include<errno.h>
#include<netinet/if_ether.h>
#include<net/ethernet.h>
#include<netinet/ether.h>
#include<netinet/udp.h>


#define PORT 8080

int main() {
    int sfd;
    struct sockaddr_in server_addr;
    char message[] = "Hello";

    // Create a socket
    sfd = socket(AF_INET, SOCK_RAW, 254); //As we are sending through UDP, a udp header will be added to this and if we use SOCK_RAW, udp header won't be added
    if (sfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.2");

    // Send a message to the receiver
    sendto(sfd, message, strlen(message), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Close the socket
    close(sfd);

    return 0;
}
