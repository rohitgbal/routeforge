#ifndef ROUTEFORGE_ROUTE4_H
#define ROUTEFORGE_ROUTE4_H

#include <stddef.h>
#include <stdint.h>

struct route4 {
    char iface[64];
    uint32_t destination;
    uint32_t gateway;
    uint32_t flags;
    uint32_t metric;
    uint32_t mask;
};

int route4_parse(const char *line, struct route4 *route);
int route4_format_address(uint32_t address, char *text, size_t text_size);
int route4_print(void);

#endif
