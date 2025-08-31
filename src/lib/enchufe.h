#ifndef ENCHUFE_H_
#define ENCHUFE_H_
#include <errno.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#define try(a) do { \
		if ((a) < 0) { \
			fprintf(stderr, "[ERROR]: %s:%d In function %s: %s\n", __FILE__, __LINE__, __FUNCTION__, strerror(errno)); \
			exit (EXIT_FAILURE); \
		} \
	} while(0)

typedef int EnchufeFD;

typedef union {
	uint8_t bytes[4];
	uint32_t ip;
} IPv4;

typedef struct {
	EnchufeFD fd;
	struct sockaddr_in addr;
	socklen_t addrlen;
} Enchufe;

typedef struct {
	struct sockaddr_in addr;
	socklen_t addrlen;
} Receptaculo;

EnchufeFD enchufa();
Enchufe amarra(EnchufeFD fd, IPv4 ip, uint16_t port);
Enchufe acepta(Enchufe enchufe);
void zumba(Enchufe enchufe, const char* msg);
void escucha(Enchufe enchufe, size_t len);
void desenchufa(Enchufe enchufe);
void recibe(Enchufe enchufe, char* buf, size_t nbytes);
void conecta(Enchufe enchufe);
Receptaculo receptaculo(IPv4 ip, uint16_t port);

#endif // ENCHUFE_H_ header
