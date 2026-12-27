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
// #include <netinet/ether.h>
#include <time.h>

int recv_fd(int sfd){
    struct msghdr msg;
    struct iovec iov[1];
    struct cmsghdr *cmsg=NULL;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    char data[1];

    memset(&msg, 0, sizeof(struct msghdr));
    memset(ctrl_buf, 0, CMSG_SPACE(sizeof(int)));

    iov[0].iov_base=data;
    iov[0].iov_len=sizeof(data);

    msg.msg_name=NULL;
    msg.msg_namelen=0;
    msg.msg_control=ctrl_buf;
    msg.msg_controllen=CMSG_SPACE(sizeof(int));
    msg.msg_iov=iov;
    msg.msg_iovlen=1;

    recvmsg(sfd, &msg, 0);
    cmsg=CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level=SOL_SOCKET;
    cmsg->cmsg_type=SCM_RIGHTS;
    cmsg->cmsg_len=CMSG_LEN(sizeof(int));

    return *((int*)CMSG_DATA(cmsg));
}

struct msg_hdr
{
    long type;
    char buff[512];
} message;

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

int main(){
    //----------------------------------------------------------------------------------
    //Shared memory related data
    key_t key;
    int shmid1, shmid2;
    key=ftok("shmfile1", 65);
    shmid1=shmget(key, 1024, IPC_CREAT|0666);
    shmptr=(struct fuel_data*)shmat(shmid1, NULL, 0);
    
    //----------------------------------------------------------------------------------
    //Socket related data
    int usfd, nsfd, ret;
    struct sockaddr_un uaddr;
    
    //----------------------------------------------------------------------------------
    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    //Address Reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));
    //Address Initialization....
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    // unlink(argv[1]);
    strcpy(uaddr.sun_path, "mypath");
    //Connect....
    ret=connect(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("connect");
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully....\n");
    
    //----------------------------------------------------------------------------------
    //Receive the fd
    while(1){
        printf("-------------------------------------------------\n");
        printf("Receiving fd....\n");
        nsfd=recv_fd(usfd);
        printf("Received fd....\n");
        printf("Vehicle : %d arrived\n", shmptr->total_vehicles);

	//----------------------------------------------------------------------------------
	//Receive the message about the vehicle details (Fuel type, Quantity, Vehicle ID)
        key_t key; int msqid;
        key = ftok("myqueue", 65);
        msqid = msgget(key, 0666 | IPC_CREAT);
        if(msqid<0){
            perror("msgget");
            exit(EXIT_FAILURE);
        }
        char fuelname[100];
        int value, vehicle_id;
        printf("Waiting for a message from dispenser...\n");
        ret=msgrcv(msqid, &message, sizeof(message.buff), 1, 0);
        if(ret<0){
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }
        printf("Message from the dispenser : %s\n", message.buff);
        sscanf(message.buff, "%s %d %d", fuelname, &value, &vehicle_id);
        printf("Fuel type - %s\n", fuelname);
        printf("Quantity - %d litres\n", value);
        printf("Vehicle ID - %d\n", vehicle_id);
	//----------------------------------------------------------------------------------
	//Generate random number for storing the vehicle details in the bill book if the random number generated is odd
        int n=rand()%1000000*9;
        printf("The random no generated is : %d\n", n);
        if(n%2!=0){ //Storing bill only in few cases
             for(int i=0; i<shmptr->total_vehicles; i++){
                 if(vehicle_id==shmptr->vehicle_id[i]){
                    printf("changing the flag at vehicle : %d...\n", i+1);
                     shmptr->vehicle_flag[i]=1;
                 }
            }
        }
	//----------------------------------------------------------------------------------
	//Calculate the Price incurred and send it to the vehicle
        int price=value*100;
        char bill[300];
        sprintf(bill, "Fuel Type - %s | Price : %d", fuelname, price);
        send(nsfd, bill, strlen(bill)+1, 0);
        printf("Bill sent to the vehicle - %d....\n\n", shmptr->total_vehicles);
   	//----------------------------------------------------------------------------------
    }
    return 0;
}
