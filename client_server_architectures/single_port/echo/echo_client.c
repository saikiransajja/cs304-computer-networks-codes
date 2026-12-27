#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/signal.h>
int cfd;
struct sockaddr_in serAdd;
pthread_t ptid, ptid1;
void errExit(char *err)
{
    perror(err);
    exit(EXIT_FAILURE);
}
void *screenInput(void *arg)
{
    char buff[1024];
    while (1)
    {
        int bytes = read(0, buff, 1024);
        send(cfd, buff, bytes, 0);
    }
}
void *receiveMsg(void *arg)
{
    char buff[1024];
    while (1)
    {
        int rsize = recv(cfd, buff, 1024, 0);
        write(1, buff, rsize);
    }
}
void handler(int signum)
{
    printf("\nClosing client \n");
    close(cfd);
    pthread_cancel(ptid);
    pthread_cancel(ptid1);
    signal(SIGINT, SIG_DFL);
    raise(SIGINT);
}
int main(int argc, char *argv[])
{
    signal(SIGINT, handler);
    if ((cfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        errExit("Error in socket");
    serAdd.sin_family = AF_INET;
    serAdd.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &serAdd.sin_addr) <= 0)
        errExit("error in inet");
    if (connect(cfd, (struct sockaddr *)&serAdd, sizeof(serAdd)) < 0)
        errExit("Error at connect");
    pthread_create(&ptid, NULL, &screenInput, NULL);
    pthread_create(&ptid1, NULL, &receiveMsg, NULL);
    pthread_join(ptid1, NULL);
}