#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
	int c(0);
	int pp[2];
	char buff[20];
	pipe(pp);
	c=fork();
	//parent process
	if(c>0){
		close(pp[0]);
		write(pp[1], "Sai Kiran Sajja", 15);
		wait(NULL);
	}
	//child process
	else{
		close(pp[1]);
		read(pp[0], buff, 15);
		cout<<buff<<endl;
	}
}
