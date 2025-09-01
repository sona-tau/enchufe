#include "enchufe.h"
#include <unistd.h> // read, close and other POSIX functions
#include <sys/socket.h> // all the socket functions
#include <netinet/in.h> // sockaddr_in
#include <arpa/inet.h> // inet_pton

FD nuevo() {
	FD fd = socket(PF_INET, SOCK_STREAM, 0);
	try (fd);
	return fd;
}

Receptaculo receptaculo(IPv4 ip, Port port) {
	struct sockaddr_in name = {
		.sin_family = AF_INET,
		.sin_addr = ip.ip,
		.sin_port = port,
	};
	return (Receptaculo){
		.addr = name,
		.addrlen = sizeof(name),
	};
}

Enchufe aplasta(FD fd, Receptaculo rec) {
	return (Enchufe){
		.fd = fd,
		.addr = rec.addr,
		.addrlen = rec.addrlen,
	};
}

void conecta(Enchufe enchufe) {
	try (connect(enchufe.fd, (const struct sockaddr*)&enchufe.addr, enchufe.addrlen));
}

void amarra(Enchufe enchufe) {
	try (bind(enchufe.fd, (struct sockaddr*)&enchufe.addr, enchufe.addrlen));
}

void escucha(Enchufe enchufe, size_t len) {
	listen(enchufe.fd, len);
}

Enchufe acepta(Enchufe enchufe) {
	FD fd = accept(enchufe.fd, (struct sockaddr*)&enchufe.addr, &enchufe.addrlen);
	try (fd);
	return (Enchufe){
		.fd = fd,
		.addr = enchufe.addr,
		.addrlen = enchufe.addrlen,
	};
}

void zumba(Enchufe enchufe, Buffer buf) {
	try (write(enchufe.fd, buf.buf, buf.len));
}

void recibe(Enchufe enchufe, Buffer buf) {
	try (read(enchufe.fd, buf.buf, buf.len));
}

void desenchufa(Enchufe enchufe) {
	close(enchufe.fd);
}

Buffer atob(const char* str) {
	return (Buffer){
		.buf = (Byte*)str,
		.len = strlen(str),
	};
}
