#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/signal.h>
#include <stdlib.h>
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
    if (argc < 2 || argc > 2)
    {
        perror("Port Error");
        exit(EXIT_FAILURE);
    }
    signal(SIGINT, handler);
    if ((cfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        errExit("Error in socket");
    serAdd.sin_family = AF_INET;
    serAdd.sin_port = htons(atoi(argv[1]));
    if (inet_pton(AF_INET, "127.0.0.1", &serAdd.sin_addr) <= 0)
        errExit("error in inet");
    if (connect(cfd, (struct sockaddr *)&serAdd, sizeof(serAdd)) < 0)
        errExit("Error at connect");
    char *buff[3] = {"serHelp", "Freelance", "TV"};
    int index = -1;
    printf("Select service \n");
    for (int j = 0; j < 3; j++)
    {
        printf("%d  %s\n", j, buff[j]);
    }
    scanf("%d", &index);
    if (index < 0 || index > 2)
    {
        printf("Invalid service \n");
        exit(EXIT_FAILURE);
    }
    char in[1];
    in[0] = index + '0';
    printf("%s \n", in);
    send(cfd, in, 1, 0);
    pthread_create(&ptid, NULL, &screenInput, NULL);
    pthread_create(&ptid1, NULL, &receiveMsg, NULL);
    pthread_join(ptid1, NULL);
}