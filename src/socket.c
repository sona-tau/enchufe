#include <sys/socket.h>
#include <netinet/in.h>
#include "socket.h"
#include "utils.h"

Socket get_socket(enum SocketType type, uint32_t addr, uint16_t port) {
	struct sockaddr_in name = {
		.sin_family = AF_INET,
		.sin_addr.s_addr = htonl(addr),
		.sin_port = htons(port),
	};

	int sock;
	switch (type) {
		case TCP: {
			try (sock = socket(PF_INET, SOCK_STREAM, 0));
		} break;
		case UDP: {
			try (sock = socket(PF_INET, SOCK_DGRAM, 0));
		} break;
		default: {
			fprintf(stderr, "[ERROR]: Bad SocketType.\n");
			exit (EXIT_FAILURE);
		};
	};

	try (bind(sock, (const struct sockaddr*)&name, sizeof(name)));

	return (Socket){
		.socket = sock,
		.addr = name,
		.addrlen = sizeof(name)
	};
}
