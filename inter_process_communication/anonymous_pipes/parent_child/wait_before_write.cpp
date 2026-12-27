#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
    int c=0;
    int pp[2];
    char buff[20];
    pipe(pp);
    c=fork();
    if(c>0){
        wait(NULL);
        cout<<"This is parent process\n";
        close(pp[0]);
        write(pp[1], "sai\n", 10);
    }
    else{
        cout<<"This is child process\n";
        close(pp[1]);
        read(pp[0], buff, 10);
        cout<<buff;
    }
}