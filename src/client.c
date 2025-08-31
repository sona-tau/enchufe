#include <stdio.h>
#include <unistd.h>
#include "lib/enchufe.h"
#include "lib/log.h"
#define BUF_LEN 0x100

int main() {
	EnchufeFD fd = enchufa();
	Receptaculo rec = receptaculo((IPv4){127,0,0,1}, 42069);
	Enchufe enchufe = {
		.fd = fd,
		.addr = rec.addr,
		.addrlen = rec.addrlen,
	};
	log_info("Got socket: %d\n", enchufe.fd);

	log_info("Connecting to socket.\n");
	conecta(enchufe);

	char in_buf[BUF_LEN] = {0};
	char out_buf[BUF_LEN] = {0};

	log_info("Reading from socket.\n");
	recibe(enchufe, in_buf, BUF_LEN - 1);
	log_info("Received a message: %s", in_buf);
	memset(in_buf, 0, BUF_LEN);

	while (1) {
		log_info("Sending message: ");

		char *rec = fgets(out_buf, BUF_LEN - 1, stdin);
		if (rec == NULL) try(-1);
		zumba(enchufe, out_buf);
		memset(out_buf, 0, BUF_LEN);

		recibe(enchufe, in_buf, BUF_LEN - 1);
		log_info("Received a message: %s", in_buf);
		memset(in_buf, 0, BUF_LEN);
	}

	desenchufa(enchufe);
	return 0;
}
