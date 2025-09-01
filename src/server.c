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

		Buffer msg = atob("[ECHO]: You have succesfully connected to the echo server.\n");
		log_info("Sending message: %s", msg);
		zumba(cliente, msg);

		char* data[BUF_LEN];
		Buffer buf = {
			.buf = (Byte*)data,
			.len = BUF_LEN,
		};

		while (1) {
			recibe(cliente, buf);
			log_info("Read message: %s", buf.buf);
			log_info("Sending message: %s", buf.buf);
			zumba(cliente, buf);
			memset(buf.buf, 0, buf.len);
		}

		desenchufa(cliente);
	}
	return NULL;
}


int main() {
	FD fd = nuevo();
	Receptaculo rec = receptaculo((IPv4){127,0,0,1}, htons(42069));
	Enchufe enchufe = aplasta(fd, rec);

	amarra(enchufe);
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
