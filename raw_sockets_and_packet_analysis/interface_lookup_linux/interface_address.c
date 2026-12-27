#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    struct ifreq ifr;

    char ifname[10] = "eth0";

    sock = socket(AF_INET, SOCK_STREAM, 0);

    //Type of address to retrieve - IPv4 IP address
    ifr.ifr_addr.sa_family = AF_INET;

    //Copy the interface name in the ifreq structure
    strncpy(ifr.ifr_name , ifname , 16);

    if((ioctl(sock, SIOCGIFADDR, &ifr))<0){
    	perror("ioctl");
    }

    close(sock);

    //display result
    printf("%s - %s\n" , ifname , inet_ntoa(( (struct sockaddr_in *)&ifr.ifr_addr )->sin_addr) );

    return 0;
}
