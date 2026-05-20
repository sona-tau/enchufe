#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "enchufe.h"
#include "test.h"

#define MSG "ping"

/* Bind to port 0 (OS picks a free port), return the assigned port in
   network byte order via *out_port. */
static Enchufe bind_ephemeral(IPv4 ip, Port *out_port) {
    Enchufe s = enchufa(ip, htons(0));
    amarra(s);

    struct sockaddr_in actual = {0};
    socklen_t alen            = sizeof(actual);
    getsockname(s.fd, (struct sockaddr *)&actual, &alen);
    *out_port = actual.sin_port; /* already network byte order */
    return s;
}

static void test_send_recv(void) {
    IPv4 lo  = {.bytes = {127, 0, 0, 1}};
    Port port = 0;
    Enchufe server = bind_ephemeral(lo, &port);
    escucha(server, 1);

    pid_t pid = fork();
    ASSERT(pid >= 0);

    if (pid == 0) {
        Enchufe client = enchufa(lo, port);
        conecta(client);
        zumba(client, atob(MSG));
        desenchufa(client);
        exit(0);
    }

    Enchufe peer = acepta(server);

    Byte raw[32] = {0};
    Buffer buf   = {.buf = raw, .len = sizeof(raw) - 1};
    size_t n     = recibe(peer, buf);

    ASSERT_EQ(n, strlen(MSG));
    ASSERT(memcmp(raw, MSG, n) == 0);

    desenchufa(peer);
    desenchufa(server);

    int status = 0;
    waitpid(pid, &status, 0);
    ASSERT(WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

static void test_multi_send(void) {
    IPv4 lo  = {.bytes = {127, 0, 0, 1}};
    Port port = 0;
    Enchufe server = bind_ephemeral(lo, &port);
    escucha(server, 1);

    pid_t pid = fork();
    ASSERT(pid >= 0);

    if (pid == 0) {
        Enchufe client = enchufa(lo, port);
        conecta(client);
        zumba(client, atob("foo"));
        zumba(client, atob("bar"));
        desenchufa(client);
        exit(0);
    }

    Enchufe peer = acepta(server);

    /* Accumulate until EOF (child closes socket). */
    Byte raw[64] = {0};
    size_t total  = 0;
    while (total < sizeof(raw) - 1) {
        Buffer b = {.buf = raw + total, .len = sizeof(raw) - 1 - total};
        size_t n  = recibe(peer, b);
        if (n == 0) break;
        total += n;
    }

    ASSERT(memcmp(raw, "foobar", 6) == 0);

    desenchufa(peer);
    desenchufa(server);

    int status = 0;
    waitpid(pid, &status, 0);
    ASSERT(WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

int main(void) {
    test_send_recv();
    test_multi_send();
    printf("test_network: all tests passed\n");
    return 0;
}
