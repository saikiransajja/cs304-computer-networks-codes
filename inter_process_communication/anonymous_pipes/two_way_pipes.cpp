#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
	int pp1[2], pp2[2];
	char buff1[20], buff2[20];
	int c=0;
	pipe(pp1);
	pipe(pp2);
	c=fork();
	//0-read 1-write
	//parent process
	if(c>0){
		close(pp1[0]);
		close(pp2[1]);
		write(pp1[1], "Sai -> child", 20);
		wait(NULL);
		read(pp2[0], buff2, 20);
		cout<<buff2<<endl;
	}
	//child process
	else{
		close(pp1[1]);
		close(pp2[0]);
		write(pp2[1], "Kiran -> parent", 20);
		read(pp1[0], buff1, 20);
		cout<<buff1<<endl;
	}
}
