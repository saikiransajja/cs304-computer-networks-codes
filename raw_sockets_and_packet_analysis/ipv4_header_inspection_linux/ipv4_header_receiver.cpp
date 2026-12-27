#include <iostream>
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

using namespace std;

void print_ipheader(struct iphdr *ip)
{
	cout << "------------------------\n";
	cout << "Printing IP header....\n";
	cout << "IP version:" << (unsigned int)ip->version << endl;
	cout << "IP header length:" << (unsigned int)ip->ihl << endl;

	cout << "Type of service:" << (unsigned int)ip->tos << endl;
	cout << "Total ip packet length:" << ntohs(ip->tot_len) << endl;
	cout << "Packet id:" << ntohs(ip->id) << endl;
	cout << "Time to leave :" << (unsigned int)ip->ttl << endl;
	cout << "Protocol:" << (unsigned int)ip->protocol << endl;
	cout << "Check:" << ip->check << endl;
	cout << "Source ip:" << inet_ntoa(*(in_addr *)&ip->saddr) << endl;
	// printf("%pI4\n",&ip->saddr );
	cout << "Destination ip:" << inet_ntoa(*(in_addr *)&ip->daddr) << endl;
	cout << "End of IP header\n";
	cout << "------------------------\n";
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

	char buffer[65536]; // Adjust the buffer size as needed
	struct sockaddr_in server;
	socklen_t server_len = sizeof(server);

	// Receive the packet with IP header
	cout << "Receiving \n";
	ssize_t bytes_received = recvfrom(rsfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server, &server_len);
	if (bytes_received < 0)
	{
		perror("recvfrom");
		return 1;
	}
	cout << "Received \n";
	cout<<"Raw : "<<buffer<<endl;
	struct iphdr *ip = (struct iphdr *)buffer;
	print_ipheader(ip);
	cout << (buffer + (ip->ihl) * 4) << endl;
}
