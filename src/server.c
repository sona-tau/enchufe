#include "log.h"
#include "socket.h"
#include "utils.h"
#include <unistd.h>


int main() {
	int sock = socket(PF_INET, SOCK_STREAM, 0);

	struct sockaddr_in name = {
		.sin_family = AF_INET,
		.sin_addr.s_addr = htonl(INADDR_LOOPBACK),
		.sin_port = htons(42069),
	};
	socklen_t addrlen = sizeof(name);

	try (bind(sock, (const struct sockaddr*)&name, sizeof(name)));

	try (listen(sock, 3));
	log_info("Listening on socket.");

	int client = accept(sock, (struct sockaddr*)&name, &addrlen);
	log_info("Accepted client connection.");

	if (client == -1) {
		fprintf(stderr, "[ERROR]: Client connection: %s\n", strerror(errno));
		return 1;
	}

	char msg[] = "[ECHO]: You have succesfully connected to the echo server.\n";
	send(client, msg, strlen(msg), 0);

	/*
	 * Time to read :3
	 */
	char buf[0x100] = {0};
	while (1) {
		try (read(client, buf, 0x100 - 1));
		if (buf[0] == 'q' && strlen(buf) == 1) break;
		send(client, buf, strlen(buf), 0);
		size_t len = strlen(buf);
		for (size_t i = 0; i < len; ++i) buf[i] = '\0';
	}



	close(client);
	close(sock);
	return 0;
}
