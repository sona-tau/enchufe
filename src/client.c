#include "log.h"
#include "socket.h"
#include "utils.h"
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>


int main() {
	int sock = socket(PF_INET, SOCK_STREAM, 0);
	try (sock);
	log_info("Created socket.");

	struct sockaddr_in server_addr = {
		.sin_family = AF_INET,
		.sin_port = htons(42069),
	};

	try (inet_pton(AF_INET, "100.96.176.98", &server_addr.sin_addr));


	try (connect(sock, (const struct sockaddr*)&server_addr, sizeof(server_addr)));
	log_info("Connected socket to server.");

	/*
	 * Time to write :3
	 */
	char buf[0x1000] = {0};
	char msg[0x100] = {0};

	try (read(sock, buf, 0x1000 - 1));
	printf("[INFO]: Received a message.\n%s\n", buf);

	while (1) {
		printf("[INFO]: Sending message:\n>\t");
		fgets(msg, 0x100 - 1, stdin);
		msg[strlen(msg) - 1] = '\0';
		send(sock, msg, strlen(msg), 0);

		size_t len = read(sock, buf, 0x1000 - 1);
		try (len);
		buf[len] = '\0';
		printf("[INFO]: Received a message:\n>\t%s\n", buf);
	}

	close(sock);
	return 0;
}
