#include "enchufe.h"
#include <unistd.h>
#include <stdint.h>
#include <sys/socket.h> // all the socket functions
#include <netinet/in.h> // sockaddr_in
#include <arpa/inet.h> // inet_pton



EnchufeFD enchufa() {
	int sockfd = socket(PF_INET, SOCK_STREAM, 0);
	try (sockfd);
	return sockfd;
}

Enchufe amarra(EnchufeFD fd, IPv4 ip, uint16_t port) {
	struct sockaddr_in name = {
		.sin_family = AF_INET,
		.sin_addr = ip.ip,
		.sin_port = htons(port),
	};

	Enchufe enchufe = {
		.fd = fd,
		.addr = name,
		.addrlen = sizeof(name),
	};

	try (bind(enchufe.fd, (struct sockaddr*)&enchufe.addr, enchufe.addrlen));
	return enchufe;
}

Enchufe acepta(Enchufe enchufe) {
	EnchufeFD fd = accept(enchufe.fd, (struct sockaddr*)&enchufe.addr, &enchufe.addrlen);
	try (fd);
	return (Enchufe){
		.fd = fd,
		.addr = enchufe.addr,
		.addrlen = enchufe.addrlen,
	};
}

void zumba(Enchufe enchufe, const char* msg) {
	send(enchufe.fd, msg, strlen(msg), 0);
}

void escucha(Enchufe enchufe, size_t len) {
	listen(enchufe.fd, len);
}

void desenchufa(Enchufe enchufe) {
	close(enchufe.fd);
}

void recibe(Enchufe enchufe, char* buf, size_t nbytes) {
	try (read(enchufe.fd, buf, nbytes));
}

void conecta(Enchufe enchufe) {
	try (connect(enchufe.fd, (const struct sockaddr*)&enchufe.addr, enchufe.addrlen));
}

Receptaculo receptaculo(IPv4 ip, uint16_t port) {
	struct sockaddr_in name = {
		.sin_family = AF_INET,
		.sin_addr = ip.ip,
		.sin_port = htons(port),
	};
	return (Receptaculo){
		.addr = name,
		.addrlen = sizeof(name),
	};
}
