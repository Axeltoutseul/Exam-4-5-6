#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/time.h>

int sockfd = 0;
int max_fd;
int id_array[5000];
char *message = NULL;
char *msg_array[5000];
char to_display[1024];
char buffer[1024];
fd_set readfds, writefds, active;

int	extract_message(char **buf, char **msg)
{
	char	*newbuf;
	int		i;

	*msg = 0;
	if (*buf == 0)
		return (0);
	i = 0;
	while ((*buf)[i])
	{
		if ((*buf)[i] == '\n')
		{
			newbuf = calloc(1, sizeof(*newbuf) * (strlen(*buf + i + 1) + 1));
			if (newbuf == 0)
				return (-1);
			strcpy(newbuf, *buf + i + 1);
			*msg = *buf;
			(*msg)[i + 1] = 0;
			*buf = newbuf;
			return (1);
		}
		i++;
	}
	return (0);
}

char	*str_join(char *buf, char *add)
{
	char	*newbuf;
	int		len;

	if (buf == 0)
		len = 0;
	else
		len = strlen(buf);
	newbuf = malloc(sizeof(*newbuf) * (len + strlen(add) + 1));
	if (newbuf == 0)
		return (0);
	newbuf[0] = 0;
	if (buf != 0)
		strcat(newbuf, buf);
	free(buf);
	strcat(newbuf, add);
	return (newbuf);
}

void ft_putstr_fd(const char *str, int fd)
{
	while (*str)
		write(fd, str++, 1);
}

void send_message(int fd, const char *str)
{
	for (int current_fd = 3; current_fd <= max_fd; ++current_fd)
	{
		if (FD_ISSET(current_fd, &writefds) && current_fd != fd)
			send(current_fd, str, strlen(str), 0);
	}
}

void fatal(void)
{
	ft_putstr_fd("Fatal error\n", 2);
	exit(1);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		ft_putstr_fd("Wrong number of arguments\n", 2);
		exit(0);
	}
	int connfd, len;
	int current_fd, bytes, client_id = 0;
	struct sockaddr_in servaddr, cli;
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1)
		fatal();
	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(2130706433);
	servaddr.sin_port = htons(atoi(argv[1]));
	if ((bind(sockfd, (const struct sockaddr *)&servaddr,
				sizeof(servaddr))) != 0)
		fatal();
	if (listen(sockfd, 10) != 0)
		fatal();
	FD_ZERO(&active);
	FD_SET(sockfd, &active);
	len = sizeof(cli);
	max_fd = sockfd;
	while (1)
	{
		readfds = active;
		writefds = active;
		if (select(max_fd + 1, &readfds, &writefds, NULL, NULL) < 0)
			continue;
		for (current_fd = 0; current_fd <= max_fd; ++current_fd)
		{
			if (!FD_ISSET(current_fd, &readfds))
				continue;
			if (current_fd == sockfd)
			{
				connfd = accept(sockfd, (struct sockaddr *)&cli, (socklen_t *)&len);
				if (connfd < 0)
					continue;
				if (connfd > max_fd)
					max_fd = connfd;
				id_array[connfd] = client_id++;
				FD_SET(connfd, &active);
				sprintf(to_display, "server: client %d just arrived\n", id_array[connfd]);
				send_message(connfd, to_display);
			}
			else
			{
				bytes = recv(current_fd, buffer, 1023, 0);
				if (bytes <= 0)
				{
					sprintf(to_display, "server: client %d left the server\n", id_array[current_fd]);
					send_message(current_fd, to_display);
					FD_CLR(current_fd, &active);
					close(current_fd);
					free(msg_array[current_fd]);
					msg_array[current_fd] = NULL;
				}
				else
				{
					buffer[bytes] = 0;
					msg_array[current_fd] = str_join(msg_array[current_fd], buffer);
					while (extract_message(&msg_array[current_fd], &message))
					{
						sprintf(to_display, "client %d: ", id_array[current_fd]);
						send_message(current_fd, to_display);
						send_message(current_fd, message);
						free(message);
						msg_array[current_fd] = NULL;
						message = NULL;
					}
				}
			}
		}
	}
}