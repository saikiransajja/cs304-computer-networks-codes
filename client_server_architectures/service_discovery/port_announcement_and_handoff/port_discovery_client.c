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

#define BUF_LEN 65536

void print_ipheader(struct iphdr* ip) {
    printf("------------------------\n");
    printf("Printing IP header....\n");
    printf("IP version: %u\n", (unsigned int)ip->version);
    printf("IP header length: %u\n", (unsigned int)ip->ihl);
    printf("Type of service: %u\n", (unsigned int)ip->tos);
    printf("Total ip packet length: %u\n", ntohs(ip->tot_len));
    printf("Packet id: %u\n", ntohs(ip->id));
    printf("Time to live: %u\n", (unsigned int)ip->ttl);
    printf("Protocol: %u\n", (unsigned int)ip->protocol);
    printf("Check: %u\n", ip->check);
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr*)&(ip->saddr)));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr*)&(ip->daddr)));
    printf("End of IP header\n");
    printf("------------------------\n");
}

int main(int argc,char **argv)
{
	int rsfd = socket(AF_INET, SOCK_RAW, 254);
    if (rsfd == -1) {
        perror("Socket error");
        return 0;
    }
    
    char buf[BUF_LEN];
    ssize_t bytes_received;
	// int l=1;
    // while (l--) {
    //     printf("Start\n");
    //     bytes_received = recvfrom(rsfd, buf, BUF_LEN, 0, NULL, NULL);
    //     printf("Bytes received : %ld\n", bytes_received);
    //     printf("Length size of ip header : %ld\n", sizeof(struct iphdr));
    //     printf("Length size of udp header : %ld\n", sizeof(struct udphdr));
    //     if (bytes_received == -1) {
    //         perror("Receive error");
    //     } else {
    //         struct ethhdr* eth_header = (struct ethhdr*)buf;
    //         struct iphdr* ip_header = (struct iphdr*)(buf);
    //         //print_ipheader(ip_header);
    //         unsigned short iphdrlen;
    //         iphdrlen = ip_header->ihl*4;
    //         struct udphdr *udp=(struct udphdr*)(buf + sizeof(struct iphdr) + sizeof(struct udphdr));
    //         unsigned char * data = (buf + sizeof(struct iphdr) + sizeof(struct udphdr));
    //         printf("Received Data: %s\n",data);
    //         print_ipheader(ip_header);
    //     }
    //     //break;
    // }
    
    printf("Start\n");
    bytes_received = recvfrom(rsfd, buf, BUF_LEN, 0, NULL, NULL);
    printf("Bytes received : %ld\n", bytes_received);
    printf("Length size of ip header : %ld\n", sizeof(struct iphdr));
    printf("Length size of udp header : %ld\n", sizeof(struct udphdr));
    
    if (bytes_received < 0) {
            perror("Receive error");
    }
    struct ethhdr* eth_header = (struct ethhdr*)buf;
    struct iphdr* ip_header = (struct iphdr*)(buf);
    unsigned short iphdrlen;
    iphdrlen = ip_header->ihl*4;
    unsigned char * data = (buf + sizeof(struct iphdr));
    printf("Received Data: %s\n",data);
    print_ipheader(ip_header);
    
//-----------------------------------------------------------------------------------------------------------------------------------------
 	int portno;
 	sscanf(data, "%d", &portno);
 	printf("Port : %d\n", portno);
    
    
    int sfd, ret, port;
    struct sockaddr_in servaddr;
	printf("Socket....\n");
    //SOCKET....
    sfd=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(sfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    printf("Test2....\n");
    //ADDRESS INITIALIZATION OF IP AND PORT
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(portno);
    servaddr.sin_addr.s_addr=inet_addr("127.0.0.1");

    //CONNECT TO THE SERVER....
    sleep(1);
    ret=connect(sfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully\n");
    close(rsfd);
  
}
