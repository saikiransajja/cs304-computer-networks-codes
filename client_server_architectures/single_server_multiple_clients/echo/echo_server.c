#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/signal.h>
int sfd, nsfd;
struct sockaddr_in serAdd;
void errExit(char *err)
{
    perror(err);
    exit(EXIT_FAILURE);
}
void handler(int signum)
{
    printf("\nClosing server \n");
    close(sfd);
    shutdown(sfd, SHUT_RDWR);
    signal(SIGINT, SIG_DFL);
    raise(SIGINT);
}
int main()
{
    signal(SIGINT, handler);

    if ((sfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
        errExit("Error at sfd");
    bzero(&serAdd, sizeof(serAdd));
    serAdd.sin_family = AF_INET;
    serAdd.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &serAdd.sin_addr) <= 0)
        errExit("error in inet");
    if (bind(sfd, (struct sockaddr *)&serAdd, sizeof(serAdd)) < 0)
        errExit("Error in binding");

    if (listen(sfd, 10) < 0)
        errExit("Error at listen");

    struct sockaddr_in cliAddr;
    int cliAdrrlen;
    while (1)
    {
        if ((nsfd = accept(sfd, (struct sockaddr *)&cliAddr, (socklen_t *)&cliAdrrlen)) < 0)
            errExit("Error at acccept");
        int c = 0;
        c = fork();
        if (c == 0)
        {
            close(sfd);
            while (1)
            {
                char buff[1024];
                int rsize = recv(nsfd, buff, 1024, 0);
                write(1, buff, rsize);
                send(nsfd, buff, rsize, 0);
            }
        }
        else
        {
            close(nsfd);
        }
    }
}