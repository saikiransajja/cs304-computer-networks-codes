#include <bits/stdc++.h>
#include <signal.h>
#include <sys/shm.h>
using namespace std;
int fpid;
int* writes,*reads;
void handler(int sgno,siginfo_t* info,void* context)
{
	if(sgno==SIGUSR1)
	{
		cout<<"Sent by "<<info->si_pid<<": ";
		cout<<info->si_value.sival_int<<endl;
//		char* msg = (char*)info->si_value.sival_ptr;
//		cout<<msg<<endl;
	}
}
int main()
{
	struct sigaction sa;
	sa.sa_sigaction=handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1,&sa,NULL);
	
	key_t w = ftok("1",100);
	key_t r = ftok("2",25);
	int ww = shmget(w,1024,IPC_CREAT|0666);
	int rr = shmget(r,1024,IPC_CREAT|0666);
	writes = (int*)shmat(ww,NULL,0);
	reads = (int*)shmat(rr,NULL,0);
	*writes = getpid();
	sleep(5);
	fpid = *reads;
	*reads=-1;
	int msgs = 5;
	cout<<getpid()<<" "<<fpid<<endl;
	while(msgs--)
	{
		union sigval sv ;
		int x;cin>>x;
//		string s;
//		cin>>s;
//		const char* temp = s.c_str();
//		char* msg = (char*)temp;
//		sv.sival_ptr = msg;
		sv.sival_int = x;
		sigqueue(fpid,SIGUSR2,sv);
		pause();
	}
	return 0;
}