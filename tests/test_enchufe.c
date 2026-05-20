#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "enchufe.h"
#include "test.h"

static void test_atob_len(void) {
    Buffer b = atob("hello");
    ASSERT_EQ(b.len, 5);
}

static void test_atob_contents(void) {
    Buffer b = atob("hello");
    ASSERT(memcmp(b.buf, "hello", 5) == 0);
}

static void test_atob_empty(void) {
    Buffer b = atob("");
    ASSERT_EQ(b.len, 0);
}

static void test_nuevo_valid_fd(void) {
    FD fd = nuevo();
    ASSERT(fd >= 0);
    close(fd);
}

static void test_receptaculo_fields(void) {
    IPv4 ip    = {.bytes = {127, 0, 0, 1}};
    Port port  = htons(8080);
    Receptaculo r = receptaculo(ip, port);
    ASSERT_EQ(r.addr.sin_family, AF_INET);
    ASSERT_EQ(r.addr.sin_port, port);
    ASSERT_EQ(r.addr.sin_addr.s_addr, ip.ip);
    ASSERT_EQ(r.addrlen, (socklen_t)sizeof(struct sockaddr_in));
}

static void test_aplasta_copies_fields(void) {
    FD fd     = nuevo();
    IPv4 ip   = {.bytes = {127, 0, 0, 1}};
    Port port = htons(9090);
    Receptaculo r = receptaculo(ip, port);
    Enchufe e     = aplasta(fd, r);
    ASSERT_EQ(e.fd, fd);
    ASSERT_EQ(e.addr.sin_port, r.addr.sin_port);
    ASSERT_EQ(e.addr.sin_addr.s_addr, r.addr.sin_addr.s_addr);
    ASSERT_EQ(e.addrlen, r.addrlen);
    close(fd);
}

int main(void) {
    test_atob_len();
    test_atob_contents();
    test_atob_empty();
    test_nuevo_valid_fd();
    test_receptaculo_fields();
    test_aplasta_copies_fields();
    printf("test_enchufe: all tests passed\n");
    return 0;
}
