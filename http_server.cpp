#include <stdio.h>
#include <stdlib.h>

#include <sys/types.h>
#include <sys/socket.h>

#include <netinet/in.h>
#include <unistd.h>

#include <fcntl.h>
#include <climits>

size_t	ft_strlen(const char *s)
{
	size_t	ind;

	ind = 0;
	if (s)
		while (s[ind])
			ind++;
	return (ind);
}

char	*ft_strcat(char *dest, char const *src)
{
	int	ind;
	int	ind2;

	if (dest == NULL)
		return (NULL);
	ind = -1;
	ind2 = ft_strlen(dest);
	if (src == NULL)
		return (dest);
	while (src[++ind] != '\0')
		dest[ind2++] = src[ind];
	dest[ind2] = '\0';
	return (dest);
}

int	main()
{
	int	html_datafd;

	html_datafd = open("index.html", O_RDONLY);

	if (html_datafd == -1)
		return (printf("Error opening index.html\n"));

	char response_data[1024];

	int	bytes = read(html_datafd, response_data, 1023);
	close(html_datafd);
	if (bytes == -1)
		return (printf("Error reading index.html\n"));
	response_data[bytes] = '\0';

	char http_header[2048] = "HTTP/1.0 200 OK\r\n\n";
	ft_strcat(http_header, response_data);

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
	if (listen(server_socketfd, 100) == -1)
		return (close(server_socketfd), printf("there was an error with listen\n"));
	int	client_socket;
	while (1)
	{
		// accept connections with client
		client_socket = accept(server_socketfd, NULL, NULL);
		// send information to client
		send(client_socket, http_header, sizeof(http_header), 0);
		printf("ONE LOOP\n");
	}
	close(client_socket);
	
	// send data to client

	close(server_socketfd);

	return (0);
}