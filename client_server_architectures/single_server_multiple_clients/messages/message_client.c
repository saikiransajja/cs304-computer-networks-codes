#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <strings.h>

/*
 * Little Eldian or Big Eldian form to Network byte conversion
 *
 * 16bit - htons -> host to network short --> opposite ntohs
 * 32bit - htonl -> host to network long --> opposite ntohl
 *
 *
 * Converting IP addr in string for m to numerical
 *
 * inet_pton -> presentation to network
 * inet_ntop -> numeric to presentation
 *
 */

int
main(int argc, char** argv) {

	int status;
	int sfd;
	struct sockaddr_in servaddr;

	if (argc != 2)
		exit(EXIT_FAILURE);

	sfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (sfd < 0){
		perror("socket error ");
		exit(EXIT_FAILURE);
	}

	bzero(&servaddr, sizeof(servaddr));

	servaddr.sin_family = AF_INET;
	servaddr.sin_port = htons(9877);

	status = inet_pton(AF_INET,argv[1],&servaddr.sin_addr);

	if (status == 0) {
		perror("Invalid format ");
		exit(EXIT_FAILURE);
	}
	else if (status == -1) {
		perror("inet_pton error ");
		exit(EXIT_FAILURE);
	}
	status = connect(sfd, (struct sockaddr*) &servaddr, sizeof(servaddr));
	if (status < 0) {
			perror("connect error ");
			exit(EXIT_FAILURE);
		}
	printf("Type a message : ");
	char buff[256];
	while(1){
		read(STDIN_FILENO, buff, sizeof(buff));
		write(sfd,buff,strlen(buff)+1);
	}
	

	close(sfd);

	return 0;
}
