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

typedef int FD; // short for FileDescriptor
typedef uint16_t Port;
typedef uint8_t Byte;

typedef struct {
	Byte* buf;
	size_t len;
} Buffer;

Buffer atob(const char* str);

typedef union {
	Byte bytes[4];
	uint32_t ip;
} IPv4;

typedef struct {
	FD fd;
	struct sockaddr_in addr;
	socklen_t addrlen;
} Enchufe;

typedef struct {
	struct sockaddr_in addr;
	socklen_t addrlen;
} Receptaculo;

FD nuevo();
Receptaculo receptaculo(IPv4 ip, Port port);
Enchufe aplasta(FD fd, Receptaculo rec);
void conecta(Enchufe enchufe);
void amarra(Enchufe enchufe);
void escucha(Enchufe enchufe, size_t len);
Enchufe acepta(Enchufe enchufe);
void zumba(Enchufe enchufe, Buffer in_buf);
void recibe(Enchufe enchufe, Buffer out_buf);
void desenchufa(Enchufe enchufe);

#endif // ENCHUFE_H_ header
