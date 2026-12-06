#include "route4.h"

#include "display4.h"
#include "get4.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ROUTE4_INITIAL_CAPACITY 64

int route4_format_address(uint32_t address, char *text, size_t text_size)
{
    struct in_addr addr;

    addr.s_addr = address;
    return inet_ntop(AF_INET, &addr, text, text_size) == NULL ? -1 : 0;
}

int route4_print(void)
{
    struct route4 *routes;
    size_t capacity = ROUTE4_INITIAL_CAPACITY;
    size_t count;

    routes = malloc(capacity * sizeof(*routes));
    if (routes == NULL) {
        perror("malloc");
        return -1;
    }

    for (;;) {
        if (get4_routes(routes, capacity, &count) == 0) {
            break;
        }
        if (errno != ENOBUFS || capacity > SIZE_MAX / 2 / sizeof(*routes)) {
            perror("get IPv4 routes via netlink");
            free(routes);
            return -1;
        }

        capacity *= 2;
        {
            struct route4 *larger = realloc(routes, capacity * sizeof(*routes));
            if (larger == NULL) {
                perror("realloc");
                free(routes);
                return -1;
            }
            routes = larger;
        }
    }

    display4_header();
    for (size_t index = 0; index < count; index++) {
        if (display4_route(&routes[index]) != 0) {
            free(routes);
            return -1;
        }
    }

    free(routes);
    return 0;
}
