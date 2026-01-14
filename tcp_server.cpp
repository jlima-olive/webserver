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

	// specify an adress/fd for the socket
	server_socketfd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_socketfd == -1)
		return (printf("there was an error with socket\n"));

	struct sockaddr_in server_address;

	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(port);
	server_address.sin_addr.s_addr = INADDR_ANY;

	// bind the socked fd with the available pc ip
	// information sent to ip goes to socked fd
	int bind_status = bind(server_socketfd, (struct sockaddr *)&server_address, sizeof(server_address));

	// check if the binding was successfull
	if (bind_status == -1)
		return (close(server_socketfd), printf("there was an error with bind\n"));

	// listen to a connection attempt
	if (listen(server_socketfd, __INT_MAX__) == -1)
		return (close(server_socketfd), printf("there was an error with listen\n"));
	while (1)
	{
		// accept connections with client
		int	client_socket = accept(server_socketfd, NULL, NULL);
		// send information to client
		send(client_socket, message, 256, 0);
	}
	
	// send data to client

	close(server_socketfd);
}