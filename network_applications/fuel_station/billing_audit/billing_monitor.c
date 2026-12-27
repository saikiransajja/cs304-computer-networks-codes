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

#define BUF_LEN 65536

void print_ipheader(struct iphdr* ip) {
	printf("------------------------\n");
	printf("Printing IP header....\n");
    printf("------------------------\n");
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
    printf("------------------------\n");
    printf("End of IP header\n");
    printf("------------------------\n");
}

//The shared memory related to the fuel levels left in the dispenser
struct fuel_data{
    int x, y, z;
    pid_t dispenser_pid;
    int total_vehicles;
    int nsfd[15];
    int vehicle_flag[15];
    int insufficient_flag[15];
    int vehicle_id[15];
};
struct fuel_data* shmptr;

int main(int argc, char **argv){
    //---------------------------------------------------------------------------------------------------
    int vehicle_ids[15];
    //---------------------------------------------------------------------------------------------------
    //Shared Memory Description
    key_t key;
    int shmid1;
    key=ftok("shmfile1", 65);
    shmid1=shmget(key, 1024, IPC_CREAT|0666);
    //shmptr=(struct fuel_data*)shmat(shmid1, NULL, 0);
    //---------------------------------------------------------------------------------------------------
    //Raw Socket description
	int rsfd = socket(AF_INET, SOCK_RAW, 254); //Open a raw socket for getting the details of the vehicle
    if (rsfd == -1) {
        perror("Socket error");
        return 0;
    }
    //---------------------------------------------------------------------------------------------------
    
    int connected=0;
    while(1){
    //---------------------------------------------------------------------------------------------------
    //Sniff the packet sent by the vehicle for observing it's information
        char buf[BUF_LEN]; ssize_t bytes_received;
        printf("Start\n");
        bytes_received = recvfrom(rsfd, buf, BUF_LEN, 0, NULL, NULL);
        if (bytes_received < 0) {
            perror("Receive error");
        }
    //---------------------------------------------------------------------------------------------------
    //Observe the vehicles by updating their counts
        printf("Total vehicles connected : %d\n", ++connected);
    //---------------------------------------------------------------------------------------------------
    //Print information about the vehicle
        printf("Bytes received : %ld\n", bytes_received);
        printf("Length size of ip header : %ld\n", sizeof(struct iphdr));
        printf("Length of data received : %ld\n", bytes_received-sizeof(struct iphdr));
    //---------------------------------------------------------------------------------------------------
        struct iphdr* ip_header = (struct iphdr*)(buf);
        unsigned short iphdrlen;
        iphdrlen = ip_header->ihl*4;
        unsigned char * data = (buf + sizeof(struct iphdr));
        printf("Received Data: %s\n",data);
        int value;
        sscanf(data, "%d", &value);
        print_ipheader(ip_header);
    //---------------------------------------------------------------------------------------------------
    //Store the vehicle details in an array
        printf("Vehicle ID - %d\n", value);
        vehicle_ids[connected-1]=value;
    //---------------------------------------------------------------------------------------------------
    	printf("------------------------------------------------------\n");
        if(connected==11){ //For checking all the billing info are filled....
        	key=ftok("shmfile1", 65);
    		shmid1=shmget(key, 1024, IPC_CREAT|0666);
        	shmptr=(struct fuel_data*)shmat(shmid1, NULL, 0);
        	printf("Verifying Bill Book....\n");
	//---------------------------------------------------------------------------------------------------
	//Check if all the details in the bill book are similar to the ones OBSERVED by Survelience Camera
            for(int i=0; i<shmptr->total_vehicles; i++){
            	//printf("Vehicle no - %d\n", i+1);
            	//printf("Insufficient flag : %d\n", shmptr->insufficient_flag[i]);
            	//printf("Vehicle flag : %d\n", shmptr->vehicle_flag[i]);
            	//printf("Vehicle ID : %d\n", shmptr->vehicle_id[i]);
                if((shmptr->insufficient_flag[i]==0&&shmptr->vehicle_flag[i]==0)||shmptr->vehicle_id[i]!=vehicle_ids[i]){
                	printf("The bill book was not filled by the biller for Vehicle - %d\n", i+1);
                	printf("Notifying the Dispenser to stop serving....\n");
                    kill(shmptr->dispenser_pid, SIGUSR1);
                    //printf("The bill data is incomplete\n");
                    break;
                }
            }
        }
    }
}
