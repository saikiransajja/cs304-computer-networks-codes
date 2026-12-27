#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int fd;
    char *myfifo = "saisfifo";
    mkfifo(myfifo, 0666);
    char str1[80], str2[80];
    while (1)
    {
        fd = open(myfifo, O_RDONLY);
        read(fd, str1, sizeof(str1));
        printf("Message from User 1 : %s", str1);
        close(fd);

        fd = open(myfifo, O_WRONLY);
        printf("User 2 type : ");
        fgets(str2, 80, stdin);
        write(fd, str2, strlen(str2) + 1);
        close(fd);
    }
}