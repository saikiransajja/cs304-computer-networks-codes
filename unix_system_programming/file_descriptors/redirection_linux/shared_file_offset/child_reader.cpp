#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
using namespace std;

int main(){
	string buff;
	/*for(int i=0; i<2; i++){
		getline(cin, buff);
		//cout<<endl;
	}*/
	//wait(NULL);
	//cout<<"test\n";
	while(getline(cin, buff)){
		cout<<buff<<endl;
	}
	
}
