#include "lib/log.h"
#include "lib/enchufe.h"
#include <pthread.h>
#define BUF_LEN 0x100
#define THREAD_COUNT 5

void* echo(void* args) {
	 if (args != NULL) {
		Enchufe enchufe = *(Enchufe*)args;
		Enchufe cliente = acepta(enchufe);
		log_info("Accepted client: %d\n", cliente.fd);

		char msg[] = "[ECHO]: You have succesfully connected to the echo server.\n";
		log_info("Sending message: %s", msg);
		zumba(cliente, msg);

		char buf[BUF_LEN] = {0};
		while (1) {
			recibe(cliente, buf, BUF_LEN - 1);
			log_info("Read message: %s", buf);
			log_info("Sending message: %s", buf);
			zumba(cliente, buf);
			memset(buf, '\0', sizeof(buf));
		}

		desenchufa(cliente);
	}
	return NULL;
}


int main() {
	EnchufeFD fd = enchufa();
	log_info("Socket's file descriptor is: %d\n", fd);

	Enchufe enchufe = amarra(fd, (IPv4){127,0,0,1}, 42069);

	escucha(enchufe, 5);
	log_info("Listening for a client to connect.\n");

	pthread_t threads[THREAD_COUNT];
	for (size_t i = 0; i < THREAD_COUNT; ++i)
		pthread_create(&threads[i], NULL, echo, (void*)&enchufe);
	for (size_t i = 0; i < THREAD_COUNT; ++i)
		pthread_join(threads[i], NULL);

	desenchufa(enchufe);
	return 0;
}
