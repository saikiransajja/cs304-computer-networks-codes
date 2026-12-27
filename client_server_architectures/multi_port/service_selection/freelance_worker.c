#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
int main()
{
    send(0, "Welcome to freelance service \n", 30, 0);
    while (1)
    {
        char buff[1024];
        int rsize = recv(0, buff, 1024, 0);
        write(1, buff, rsize);
        send(0, buff, rsize, 0);
    }
}