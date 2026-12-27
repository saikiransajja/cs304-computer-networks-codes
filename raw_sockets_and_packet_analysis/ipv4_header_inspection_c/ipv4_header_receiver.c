#include <time.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/select.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/un.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/if_ether.h>
#include <net/ethernet.h>
#include <netinet/ether.h>
#include <netinet/udp.h>
#include <sys/ipc.h>
#include <sys/msg.h>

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

int main(int argc, char *argv[])
{
	// Create a raw socket to receive the packet
	int rsfd = socket(AF_INET, SOCK_RAW, 254);
	if (rsfd < 0)
	{
		perror("socket");
		return 1;
	}

	char buffer[1024]; // Adjust the buffer size as needed
	struct sockaddr_in server;
	socklen_t server_len = sizeof(server);

	// Receive the packet with IP header
	printf("Receiving \n");
	ssize_t bytes_received = recvfrom(rsfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server, &server_len);
	buffer[bytes_received]='\0';
	printf("Bytes received : %ld\n", bytes_received);
	if (bytes_received < 0)
	{
		perror("recvfrom");
		return 1;
	}
	printf("Received \n");
	struct iphdr *ip = (struct iphdr *)buffer;
	print_ipheader(ip);
	
	printf("%s\n", (buffer + (ip->ihl) * 4));
}
