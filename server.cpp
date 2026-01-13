#include <stdio.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/socket.h>

#include <netinet/in.h>
#include <unistd.h>

int	main(void)
{
	char	message[256] = "Hello world!";

	// create socket
	int	server_socketfd;
	int	port = 9002;

	// specify an adress for the socket
	server_socketfd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_socketfd == -1)
		return (printf("there was an error with socket\n"));

	struct sockaddr_in server_address;

	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(port);
	server_address.sin_addr.s_addr = INADDR_ANY;

	// create a connection????
	int bind_status = bind(server_socketfd, (struct sockaddr *)&server_address, sizeof(server_address));

	// check if the connection is successfull
	if (bind_status == -1)
		return (printf("there was an error with bind\n"));
	else
		printf("bind is ok\n\n");

	if (listen(server_socketfd, 5) == -1)
		return (printf("there was an error with listen\n"));
	else
		printf("bind is ok\n\n");

	// accept connection with client
	while (1)
	{
		int	client_socket = accept(server_socketfd, NULL, NULL);
		send(client_socket, message, 256, 0);
	}
	

	// send data to client

	close(server_socketfd);
}