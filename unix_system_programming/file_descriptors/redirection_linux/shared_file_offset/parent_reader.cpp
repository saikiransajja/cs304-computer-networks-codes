#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
using namespace std;
//printing first 2 lines of the file
int main(){
	int fd1, fd2;
	//int tmp1, tmp0;
	
	string buff="";
	char buff1[100];
	char ch[1];
	
	fd1=open("infile.txt", O_RDONLY);
	fd2=open("outfile.txt", O_WRONLY);
	
	int c=0;
	c=fork();
	if(c>0){//parent process
		//wait(NULL);
		int i=0, k=0;
		//write(fd2, "Writing first 2 lines from p1 :\n", 32);
		cout<<"Writing first two lines from p1\n";
		while(k<2){
			read(fd1, ch, 1);
			while(ch[0]!='\n'){
				buff+=ch[0];
				read(fd1, ch, 1);
			}
			cout<<buff<<endl;
			buff="";
			k++;
		}
		wait(NULL);
	}
	else{//child process
		dup2(fd1, STDIN_FILENO);
		char* args[] = {"./dupcode2", NULL};
		execvp(args[0], args);
	}
}
