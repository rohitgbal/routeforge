#ifndef ROUTEFORGE_ROUTE4_H
#define ROUTEFORGE_ROUTE4_H

#include <stddef.h>
#include <stdint.h>

#include <arpa/inet.h>

/* IPv4 route fields collected from the kernel and used for display. */
struct route4 {
    char iface[64];
    uint32_t destination;
    uint32_t gateway;
    uint32_t flags;
    uint32_t metric;
    uint32_t mask;
};

/* Format a network-order IPv4 address into a dotted-decimal string. */
int route4_format_address(uint32_t address, char *text, size_t text_size);

/* Retrieve and print the IPv4 routing table. */
int route4_print(void);

#endif
