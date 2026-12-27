#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/types.h>
#include <string.h>
using namespace std;

int main(){
	int fd, c=0;
	fd=open("outfile.txt", O_WRONLY);
	c=fork();
	if(c>0){
		wait(NULL);
		cout<<"Parent Process\n";
	}
	else{
		dup2(fd, 1);
		char* args[] = {"./dup2_exec", NULL};
		execv(args[0], args);
	}
}
