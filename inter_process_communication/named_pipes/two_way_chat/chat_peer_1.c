#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main()
{
    int fd;
    char *myfifo = "saisfifo";
    mkfifo(myfifo, 0666);
    char str1[80], str2[80];
    while (1)
    {
        fd = open(myfifo, O_WRONLY);
        printf("User 1 type : ");
        fgets(str1, 80, stdin);
        write(fd, str1, strlen(str1) + 1);
        close(fd);

        fd = open(myfifo, O_RDONLY);
        read(fd, str2, sizeof(str2));
        printf("Message from User 2 : %s", str2);
        close(fd);
    }
}