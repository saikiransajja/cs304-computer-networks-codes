#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/un.h>
#include <string.h>

int send_fd(int nsfd, int fd)
{
    struct msghdr msg;
    struct iovec iov[1];         // doubt
    struct cmsghdr *cmsg = NULL; // DOUBT
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    char data[1];

    memset(&msg, 0, sizeof(struct msghdr));
    memset(ctrl_buf, 0, CMSG_SPACE(sizeof(int)));

    data[0] = ' ';
    iov[0].iov_base = data;
    iov[0].iov_len = sizeof(data);

    msg.msg_name = NULL;
    msg.msg_namelen = 0;
    msg.iov =
    msg.iov_len =
    msg.msg_control =
    msg.msg_controllen =
}

int main(int argc, char **argv)
{
    int fd, nsfd, usfd, status;
    struct sockaddr_un uaddr;
    // socket
    usfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (usfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // port reusability
    int optval = 1;
    setsockopt(usfd, SOL_SOCKET, SO_REUSEPORT | SO_REUSEADDR, &optval, sizeof(optval));

    // address initialization
    memset(&uaddr, 0, sizeof(uaddr));
    uaddr.sun_family = AF_UNIX;
    unlink(argv[1]);
    strcpy(uaddr.sun_path, argv[1]);

    // binding...
    status = bind(usfd, (struct sockaddr *)&uaddr, sizeof(uaddr));
    if (status < 0)
    {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    // opening the file
    fd = open(argv[2], O_RDONLY);
    // listening..
    listen(usfd, 1);
    while (1)
    {
        accept(usfd, NULL, 0);
    }
}