#include <stdio.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <signal.h>
#include <sys/shm.h>
int fpid;
int* writes,*reads;

void handler(int sgno,siginfo_t* info,void* context)
{
	if(sgno==SIGUSR2)
	{
		printf("Sent by %d : %d\n", info->si_pid, info->si_value.sival_int);
	}

}
int main()
{
	struct sigaction sa;
	sa.sa_sigaction=handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR2,&sa,NULL);
	
	key_t w = ftok("2",25);
	key_t r = ftok("1",100);
	int ww = shmget(w,1024,IPC_CREAT|0666);
	int rr = shmget(r,1024,IPC_CREAT|0666);
	writes = (int*)shmat(ww,NULL,0);
	reads = (int*)shmat(rr,NULL,0);
	fpid = *reads;
	*writes = getpid();
	int msgs = 5;
	printf("%d %d\n", getpid(), fpid);
	while(msgs--)
	{
		union sigval sv ;
		pause();
		int x;
		scanf("%d", &x);
		sv.sival_int = x;
		sigqueue(fpid, SIGUSR1, sv);
		// sigqueue(fpid,SIGUSR1,sv);
	}
	return 0;
}