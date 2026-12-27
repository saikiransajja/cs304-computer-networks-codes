#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>

int main()
{
	int count = 2, addrSize, PORT = 3000;
	char *serverIP[] = {"127.0.0.1", "172.20.188.178", "127.0.0.1"};
	int sfd[count];
	struct sockaddr_in serverAddr[count], clientAddr[count];
	struct pollfd pfds[count];

	for (int i = 0; i < count; i++)
	{
		sfd[i] = socket(AF_INET, SOCK_STREAM, 0);

		if (sfd[i] < 0)
		{
			printf("Socket Error\n");
			exit(1);
		}

		int opt = 1;
		setsockopt(sfd[i], SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));
		serverAddr[i].sin_family = AF_INET;
		serverAddr[i].sin_port = PORT+i;
		serverAddr[i].sin_addr.s_addr = inet_addr(serverIP[i]);

		int bf = bind(sfd[i], (struct sockaddr *)&serverAddr[i], sizeof(serverAddr[i]));
		if (bf < 0)
		{
			perror("bind");
			exit(EXIT_FAILURE);
		}

		pfds[i].fd = sfd[i];
		pfds[i].events = POLLIN;
		listen(sfd[i], 5);
	}

	printf("Listening...\n\n");

	system("gcc sum_service.c -o s1");
	// system("gcc service2.c -o s2");
	// system("gcc service3.c -o s3");
	char *args[] = {"./sn", NULL};

	while (1)
	{
		int ret = poll(pfds, count, 100);

		if (ret > 0)
		{
			for (int i = 0; i < count; i++)
			{
				if (pfds[i].revents & POLLIN)
				{
					int nsfd = accept(pfds[i].fd, (struct sockaddr *)&clientAddr[i], (socklen_t *)&addrSize);
					printf("Client to server no : %d\n", i);
					printf("Client joined!\n");

					int c = fork();
					if (c > 0) // Parent Process
					{
						close(nsfd);
					}
					else // Child Process
					{
						close(sfd[i]);

						dup2(nsfd, 1);
						dup2(nsfd, 0);

						char service[5];
						int bytes = read(nsfd, service, sizeof(service));
						service[bytes] = '\0';

						args[0] = service;
						execvp(args[0], args);
					}
				}
			}
		}
	}
	return 0;
}
