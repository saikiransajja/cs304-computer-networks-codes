#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
using namespace std;

int main(){
	int fd;
    string buff1;
	fd=open("infile.txt", O_RDONLY);
	dup2(fd, 10);
	while(getline(cin, buff1)){
        cout<<buff1<<endl;
    }
}