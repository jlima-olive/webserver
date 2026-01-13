#include <stdio.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/socket.h>

#include <netinet/in.h>
#include <unistd.h>

int	main()
{
	// create socket
	int	socketfd;
	int	port = 9002;

	// specify an adress for the socket
	socketfd = socket(AF_INET, SOCK_STREAM, 0);

	if (socketfd == -1)
		return (printf("there was an error with socket\n"));

	struct sockaddr_in server_address;

	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(port);
	server_address.sin_addr.s_addr = INADDR_ANY;

	// create a connection????
	int conneciton_status = connect(socketfd, (struct sockaddr *)&server_address, sizeof(server_address));

	// check if the connection is successfull
	if (conneciton_status == -1)
		return (printf("there was an error with connect\n"));
	else
		printf("everything is okkk\n");
	
	char	buff[256];
	
	// recieve data from the server
	recv(socketfd, buff, sizeof(buff), 0);

	printf("I recieved |%s| from the server", buff);
	close(socketfd);
}