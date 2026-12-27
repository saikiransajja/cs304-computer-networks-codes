#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>

int main(){
    int infd=open("t2.txt", O_RDONLY);
    int outfd=open("out2.txt", O_CREAT|O_RDWR);
    int a, b;
    char buff[50];
    read(infd, buff, sizeof(buff));
    // printf("%s", buff);
    sscanf(buff, "%d %d", &a, &b);
    int diff=a-b;
    char ans[50];
    sprintf(ans, "%d", diff);
    // printf("Ans = %s", ans);
    write(outfd, ans, strlen(ans)+1);
}