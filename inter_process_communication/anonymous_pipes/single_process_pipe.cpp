#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
	int pp[2];
	char buff[20];
	pipe(pp);
	write(pp[1], "Sai Kiran Sajja", 15);
	read(pp[0], buff, 15);
	cout<<buff<<endl;
}
