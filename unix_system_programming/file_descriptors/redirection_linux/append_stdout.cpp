#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
using namespace std;

int main(){
	int fd=open("outfile.txt", O_WRONLY| O_APPEND);
	dup2(fd, 1);
	cout<<"This statement will be printed in outfile.txt\n";
}
