#include <iostream>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <cstdio>
using namespace std;

int main(){
	int infd, outfd;
	int cnt=0;
	char buff[100];
	infd=open("infile.txt", O_RDONLY| O_CREAT);
	outfd=open("outfile.txt", O_WRONLY| O_APPEND);
	//cnt=read(infd, buff, 100);
	dup2(infd, STDIN_FILENO);
	cin.getline(buff, 100);
	write(outfd, buff, strlen(buff));
	//cout<<"This count of bytes read are : "<<cnt<<endl;
	//dup2(outfd, STDOUT_FILENO);
	//cout<<buff<<endl;
	close(infd);
	close(outfd);
}
