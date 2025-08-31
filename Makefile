LIB=src/lib/log.c src/lib/enchufe.c
CFLAGS=-g -lpthread

.build:
	mkdir .build

.build/server: .build
	gcc $(CFLAGS) -o .build/server src/server.c $(LIB)

run-server: .build/server
	./.build/server

.build/client: .build
	gcc $(CFLAGS) -o .build/client src/client.c $(LIB)

run-client: .build/client
	./.build/client

clean:
	rm .build/*

.PHONY: .build/server .build/client
