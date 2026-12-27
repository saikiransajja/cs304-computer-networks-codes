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

int send_fd(int sfd, int fd){
    struct msghdr msg;
    struct iovec iov[1];
    struct cmsghdr *cmsg=NULL;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    char data[1];

    memset(&msg, 0, sizeof(struct msghdr));
    memset(ctrl_buf, 0, CMSG_SPACE(sizeof(int)));

    data[0]=' ';
    iov[0].iov_base=data;
    iov[0].iov_len=sizeof(data);

    msg.msg_name=NULL;
    msg.msg_namelen=0;
    msg.msg_iov=iov;
    msg.msg_iovlen=1;
    msg.msg_controllen=CMSG_SPACE(sizeof(int));
    msg.msg_control=ctrl_buf;

    cmsg=CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level=SOL_SOCKET;
    cmsg->cmsg_type=SCM_RIGHTS;
    cmsg->cmsg_len=CMSG_LEN(sizeof(int));

    *((int*)CMSG_DATA(cmsg))=fd;
    return sendmsg(sfd, &msg, 0);
}

int unsfd1, unsfd2;
void* udsaccept1(void* args){
    int usfd=*(int *)args;
    unsfd1=accept(usfd, NULL, 0);
    printf("Accepted UDS connection for B1\n");
    return NULL;
}

void* udsaccept2(void* args){
    int usfd=*(int *)args;
    unsfd2=accept(usfd, NULL, 0);
    printf("Accepted UDS connection for B2\n");
    return NULL;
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

// struct vehicle_data{
    
// };
// struct vehicle_data* vehicleptr;

struct msg_hdr
{
    long type;
    char buff[512];
} message;

void handler(int signo){
    if(signo==SIGUSR1){
        printf("The vehicle limit exceeded, closing the dispenser\n");
        exit(0);
    }
}

int main(int argc, char** argv){
    //----------------------------------------------
    //Shared memories....
    key_t key;
    int shmid1, shmid2;
    key=ftok("shmfile1", 65);
    shmid1=shmget(key, 1024, IPC_CREAT|0666);
    shmptr=(struct fuel_data*)shmat(shmid1, NULL, 0);
    // vehicleptr=(struct vehicle_data*)shmat(shmid2, NULL, 0);
    shmptr->x=20; shmptr->y=20; shmptr->z=20;  //Initialize the petrol, diesel, gas values
    shmptr->dispenser_pid=getpid();
    shmptr->total_vehicles=0;
    for(int i=0; i<10; i++){
    	shmptr->vehicle_flag[i]=0;
    	shmptr->insufficient_flag[i]=0;
    	shmptr->vehicle_id[i]=0;
    }
    //----------------------------------------------
    //Signal related data ....
    signal(SIGUSR1, handler);
    //----------------------------------------------
    //Connection Oriented Server related data ....
    int count=3, connected=0;
    int sfd[count], nsfd, port=9000, ret;
    struct sockaddr_in servaddr[count], cliaddr[count];
    socklen_t clilen=sizeof(cliaddr[1]);
    struct pollfd pfds[count];
    //----------------------------------------------
    //UNIX Domain socket initialization part....
    pthread_t udsthread1, udsthread2;
    int usfd;
    struct sockaddr_un uaddr;

    //Socket....
    usfd=socket(AF_UNIX, SOCK_STREAM, 0);
    if(usfd<0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    //Address reusability....
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

    //Address initialization....
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family=AF_UNIX;
    unlink("mypath");
    strcpy(uaddr.sun_path,"mypath");
    
    //Binding....
    ret=bind(usfd, (struct sockaddr*)&uaddr, sizeof(uaddr));
    if(ret<0){
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(usfd, 2);
    if(pthread_create(&udsthread1, NULL, &udsaccept1, &usfd)==-1){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }
    if(pthread_create(&udsthread2, NULL, &udsaccept2, &usfd)==-1){
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // int unsfd1=accept(usfd, NULL ,0);
    // if(unsfd1<0){
    //     perror("accept");
    //     exit(EXIT_FAILURE);
    // }
    // printf("UDS Connection successful....\n");
    //----------------------------------------------

    for(int i=0; i<count; i++){
        //SOCKET.....
        sfd[i]=socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if(sfd[i]<0){
            perror("socket");
            exit(EXIT_FAILURE);
        }

        int optval = 1;
        setsockopt(sfd[i], SOL_SOCKET, SO_REUSEPORT|SO_REUSEADDR, &optval, sizeof(optval));

        //ADDRESS INITIALIZATION
        //My assumptions : PORT 1 : 9000 (petrol)| PORT 2 : 9001(deisel)| PORT 3 : 9002(gas)
        //My assumptions : IP : INADDR_ANY
        servaddr[i].sin_family=AF_INET;
        servaddr[i].sin_port=htons(port+i);
        servaddr[i].sin_addr.s_addr=htonl(INADDR_ANY);

        //BINDING....
        ret=bind(sfd[i], (struct sockaddr*)&servaddr[i], sizeof(servaddr[i]));
        if(ret<0){
            perror("bind");
            exit(EXIT_FAILURE);
        }
        // printf("Binding....\n");
        //LISTEN....
        ret=listen(sfd[i], 10);//Listen to at max 5 clients
        if(ret<0){
            perror("listen");
            exit(EXIT_FAILURE);
        }
        // printf("Listening....\n");
        //POLL INITIALIZATION
        pfds[i].fd=sfd[i];
        pfds[i].events=POLLIN;
    }

    //----------------------------------------------
    //POLLING....
    int flag=1; //For passing the fds among b1, b2 
    int empty_flag1=1, empty_flag2=1, empty_flag3=1;
    while(1){
        ret=poll(pfds, count, 10);
        if(ret>0){
            for(int i=0; i<count; i++){
                if(pfds[i].revents&POLLIN){
                    //ACCEPT CONNECTIONS FROM CLIENTS....
                    nsfd=accept(sfd[i], (struct sockaddr*)&cliaddr[i], &clilen);
                    if(nsfd<0){
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    char ip[INET_ADDRSTRLEN];
                    if(inet_ntop(AF_INET, &cliaddr[i].sin_addr, ip, sizeof(ip))==NULL){
                        perror("inet_pton");
                        exit(EXIT_FAILURE);
                    }
                    //--------------------------------------------------------------------------------------------
                    char fuelname[100];
                    if(i==0){
                        strcpy(fuelname, "petrol");
                    }
                    else if(i==1){
                        strcpy(fuelname, "deisel");
                    }
                    else if(i==2){
                        strcpy(fuelname, "gas");
                    }
                    printf("\n--------------------------------------------------\n");
                    printf("Connected to fuel type - %s | IP Address : %s | Port Address : %d\n",fuelname, ip, htons(cliaddr[i].sin_port));
                    printf("Vehicles connected : %d\n", ++connected);

                    shmptr->total_vehicles=connected; //Updating the total vehicles
                    shmptr->nsfd[connected-1]=nsfd; //String the nsfd of the vehicle
                    
                    printf("Petrol : %d| Diesel : %d| Gas : %d\n", shmptr->x, shmptr->y, shmptr->z);
                    printf("Hey...\n");
                    //--------------------------------------------------------------------------------------------
                    printf("Petrol : %d| Diesel : %d| Gas : %d\n", shmptr->x, shmptr->y, shmptr->z);
                    if(shmptr->x<=0){
                        char msg[100]="Petrol is not available!!";
                        printf("Test1\n");
                        if(empty_flag1==1){
                            for(int i=0; i<shmptr->total_vehicles; i++){
                                send(shmptr->nsfd[i], msg, strlen(msg)+1, 0);
                            }
                        }
                        printf("Warning : Petrol is insufficient!!\n");
                        empty_flag1=0;
                    } else if(shmptr->y<=0){
                    	printf("Test2\n");
                        char msg[100]="Diesel is not available!!";
                        if(empty_flag2==1){
                            for(int i=0; i<shmptr->total_vehicles; i++){
                                send(shmptr->nsfd[i], msg, strlen(msg)+1, 0);
                            }
                        }
                        printf("Warning : Diesel is insufficient!!\n");
                        empty_flag2=0;
                    } else if(shmptr->z<=0){
                        char msg[100]="Gas is not available!!";
                        printf("Test3\n");
                        if(empty_flag3==1){
                            for(int i=0; i<shmptr->total_vehicles; i++){
                                send(shmptr->nsfd[i], msg, strlen(msg)+1, 0);
                            }
                        }
                        printf("Warning : Gas is insufficient!!\n");
                        empty_flag3=0;
                    }
                    printf("Hey2\n");
                    //--------------------------------------------------------------------------------------------
                    int passflag=1;
                    char buff[100]="Welcome!!!";
                    send(nsfd, buff, strlen(buff)+1, 0);
                    //--------------------------------------------------------------------------------------------
                    char hdata[100];
                    int vehicle_id;
                    int m=recv(nsfd, &hdata, sizeof(hdata), 0);
                    sscanf(hdata, "%d", &vehicle_id);
                    printf("Vehicle id - %d\n", vehicle_id);
                    shmptr->vehicle_id[connected-1]=vehicle_id; //Updating the vehicle id
					//--------------------------------------------------------------------------------------------
                    char data[100];
                    int value;
                    int k=recv(nsfd, &data, sizeof(data), 0);
                    sscanf(data, "%d", &value);
                    printf("%s required : %d litres\n", fuelname, value);
                    if(i==0){
                        if(value>shmptr->x){
                            send(nsfd, "Not much petrol", strlen("Not much petrol")+1, 0);
                            passflag=0;
                        }
                        else{
                            char msg[100]="Petrol got filled in the vehicle, get your billing from the biller";
                            send(nsfd, msg, strlen(msg)+1, 0);
                            shmptr->x=shmptr->x-value;
                        }
                    } else if(i==1){
                        if(value>shmptr->y){
                            send(nsfd, "Not much diesel", strlen("Not much diesel")+1, 0);
                            passflag=0;
                        }
                        else{
                            char msg[100]="Diesel got filled in the vehicle, get your billing from the biller";
                            send(nsfd, msg, strlen(msg)+1, 0);
                            shmptr->y=shmptr->y-value;
                        }
                    } else if(i==2){
                        if(value>shmptr->x){
                            send(nsfd, "Not much gas", strlen("Not much gas")+1, 0);
                            passflag=0;
                        }
                        else{
                            char msg[100]="Gas got filled in the vehicle, get your billing from the biller";
                            send(nsfd, msg, strlen(msg)+1, 0);
                            shmptr->z=shmptr->z-value;
                        }
                    }
                    //--------------------------------------------------------------------------------------------
                    //Passing fds alternatively
                    key_t key; int msqid;
                    key = ftok("myqueue", 65);
                    msqid = msgget(key, 0666 | IPC_CREAT);
                    if(msqid<0){
                        perror("msgget");
                        exit(EXIT_FAILURE);
                    }
                    if(passflag==1){
                        if(flag==1){
                            int l=nsfd;
                            send_fd(unsfd1, l);
                            printf("Sent the fd to the Biller B1\n");
                            flag=0;
                        } else {
                            send_fd(unsfd2, nsfd);
                            printf("Sent the fd to the Biller B2\n");
                            flag=1;
                        }
                        //Sending message about the details of the fuel and quantity
                        char tmp[300];
						snprintf(tmp, sizeof(tmp), "%s %d %d", fuelname, value, vehicle_id);
                        strcpy(message.buff, tmp);
                        message.type=1;
                        printf("Message being sent to the biller : %s\n", message.buff);
                        msgsnd(msqid, &message, strlen(message.buff)+1, 0);
                    }
                    else{
                    	shmptr->insufficient_flag[connected-1]=1; //To say that there is no sufficient fuel in that
                    }
                }
            }
        }
    }
}
