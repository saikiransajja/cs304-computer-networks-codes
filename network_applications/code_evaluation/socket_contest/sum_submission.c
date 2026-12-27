#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>

int main(){
    int infd=open("t1.txt", O_RDONLY);
    int outfd=open("test.txt", O_CREAT|O_RDWR);
    int a, b;
    char buff[50];
    int k=read(infd, buff, sizeof(buff));
    buff[k]='\0';
    sscanf(buff, "%d %d", &a, &b);
    int sum=a+b;
    char ans[50];
    sprintf(ans, "%d", sum);
    write(outfd, ans, strlen(ans)+1);
}