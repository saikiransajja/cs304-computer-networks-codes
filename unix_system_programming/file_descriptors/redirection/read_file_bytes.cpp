#include <iostream>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
using namespace std;

int main(){
    int fd=open("infile2.txt", O_RDONLY);
    // string buff;
    char buff[100];
    // dup2(fd, STDIN_FILENO);
    int k=0;
    k=read(fd, buff, 100);
    cout<<buff<<" ";
    cout<<k<<endl;
}