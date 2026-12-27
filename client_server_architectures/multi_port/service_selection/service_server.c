#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/signal.h>
#include <poll.h>
int sfd[3], nsfd;
struct sockaddr_in serAdd;
void errExit(char *err)
{
    perror(err);
    exit(EXIT_FAILURE);
}
void handler(int signum)
{
    printf("\nClosing server \n");
    for (int i = 0; i < 3; i++)
        close(sfd[i]);
    for (int i = 0; i < 3; i++)
        shutdown(sfd[i], SHUT_RDWR);
    signal(SIGINT, SIG_DFL);
    raise(SIGINT);
}
int main()
{
    signal(SIGINT, handler);
    int port[] = {9870, 9871, 9872};
    for (int i = 0; i < 3; i++)
    {
        if ((sfd[i] = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
            errExit("Error at sfd");
        bzero(&serAdd, sizeof(serAdd));
        serAdd.sin_family = AF_INET;
        serAdd.sin_port = htons(port[i]);
        if (inet_pton(AF_INET, "127.0.0.1", &serAdd.sin_addr) <= 0)
            errExit("error in inet");
        if (bind(sfd[i], (struct sockaddr *)&serAdd, sizeof(serAdd)) < 0)
            errExit("Error in binding");

        if (listen(sfd[i], 10) < 0)
            errExit("Error at listen");
    }
    struct pollfd pfds[3];
    for (int i = 0; i < 3; i++)
    {
        pfds[i].fd = sfd[i];
        pfds[i].events = POLLIN;
    }

    struct sockaddr_in cliAddr;
    int cliAdrrlen;
    while (1)
    {
        poll(pfds, 3, 100);
        for (int i = 0; i < 3; i++)
        {
            if (pfds[i].revents & POLLIN)
            {
                if ((nsfd = accept(sfd[i], (struct sockaddr *)&cliAddr, (socklen_t *)&cliAdrrlen)) < 0)
                    errExit("Error at acccept");
                int c = 0;
                c = fork();
                if (c == 0)
                {
                    for (int j = 0; j < 3; j++)
                        close(sfd[j]);
                    char in[1];
                    dup2(nsfd, 0);
                    recv(0, in, 1, 0);
                    int index = in[0] - '0';
                    char *options[] = {"./serHelp", "./Freelance", "./TV"};
                    char *args[] = {NULL, NULL};
                    args[0] = options[index];
                    execvp(args[0], args);
                }
                else
                {
                    close(nsfd);
                }
            }
        }
    }
}