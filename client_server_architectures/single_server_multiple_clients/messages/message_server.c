#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/in.h> /* Defines internet constants and structures */
#include <arpa/inet.h> /* htonl fuction is defined here */
#include <strings.h> /* for bzero fuction */
int
main(int arg, char** argv) {

	int status;
	int sfd, nsfd;
	struct sockaddr_in servaddr, cliaddr;
	socklen_t clilen;
	pid_t childpid;

	sfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); /* creating a socket */

	if (sfd < 0){
		perror("socket error ");
		exit(EXIT_FAILURE);
	}

	bzero(&servaddr,sizeof(servaddr)); /* initializing network bytes to zero */

	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY); /* wild card IP - kernel chooses ip */
	servaddr.sin_port = htons(9877); /* adding server port */

//	inet_pton(AF_INET,"172.16.3.141",&servaddr.sin_addr);

	status = bind(sfd, (struct sockaddr*) &servaddr, sizeof(servaddr)); /* binding socket with sockaddr_in */

	if (status < 0) {
		perror("bind error ");
		exit(EXIT_FAILURE);
	}

	status = listen(sfd,13); 
	
	if (status < 0) {
		perror("listen error ");
		exit(EXIT_FAILURE);
	}

	while (1) {

		clilen = sizeof(cliaddr);
		nsfd = accept(sfd, (struct sockaddr *) &cliaddr, &clilen); /* Accepting client connection */ 
		
		if (nsfd < 0){
			perror("accept error ");
			exit(EXIT_FAILURE);
		}

		if ((childpid = fork()) == 0) {
			close(sfd);
			
			char ip[INET_ADDRSTRLEN];
			char buff[30];

			if (inet_ntop(AF_INET,(struct sockaddr*) &cliaddr, ip, sizeof(ip)) == NULL) {
				perror("inet_ntop error ");
				exit(EXIT_FAILURE);
			}

			printf("Connected to %s : %d\n",ip,ntohs(cliaddr.sin_addr.s_addr));

			read(nsfd,buff,sizeof(buff));
			printf("%s",buff);
			
			close(nsfd);
			exit(0);
		}
		close(nsfd);
	}

	return 0;
}
