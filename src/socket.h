#ifndef SOCKET_H_
#define SOCKET_H_
#include <stdint.h>
#include <netinet/in.h>

enum SocketType {
	TCP,
	UDP,
};

typedef struct {
	int socket;
	struct sockaddr_in addr;
	socklen_t addrlen;
} Socket;

Socket get_socket(enum SocketType type, uint32_t addr, uint16_t port);
#endif // SOCKET_H_ header
