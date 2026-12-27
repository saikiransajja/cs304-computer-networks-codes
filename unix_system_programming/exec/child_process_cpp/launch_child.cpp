#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
using namespace std;

int main(){
	int c=0;
	c=fork();
	if(c>0){
		cout<<"Parent Process\n";
		wait(NULL);
	}
	else{
		cout<<"Child process started\n";
		char* args[] = {"./exec", NULL};
		execvp(args[0], args);
		cout<<"Child process ended\n";
	}
}
