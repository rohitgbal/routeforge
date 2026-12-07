#include "route4.h"

#include "debug.h"
#include "display4.h"
#include "get4.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ROUTE4_INITIAL_CAPACITY 64

/* Convert a network-order IPv4 address to dotted-decimal text. */
int route4_format_address(uint32_t address, char *text, size_t text_size)
{
    struct in_addr addr;

    addr.s_addr = address;
    RF_DEBUG("formatting IPv4 address value=0x%08x buffer_size=%zu\n",
             (unsigned int)address, text_size);
    return inet_ntop(AF_INET, &addr, text, text_size) == NULL ? -1 : 0;
}

/* Fetch, then print, all routes returned by the IPv4 netlink reader. */
int route4_print(void)
{
    struct route4 *routes;
    size_t capacity = ROUTE4_INITIAL_CAPACITY;
    size_t count;

    RF_DEBUG("allocating route array with initial capacity=%zu\n", capacity);
    routes = malloc(capacity * sizeof(*routes));
    if (routes == NULL) {
        perror("malloc");
        return -1;
    }

    /* Retry with a larger array when get4_routes reports insufficient capacity. */
    for (;;) {
        RF_DEBUG("requesting routes with capacity=%zu\n", capacity);
        if (get4_routes(routes, capacity, &count) == 0) {
            break;
        }
        if (errno != ENOBUFS || capacity > SIZE_MAX / 2 / sizeof(*routes)) {
            RF_DEBUG("route retrieval failed: errno=%d\n", errno);
            perror("get IPv4 routes via netlink");
            free(routes);
            return -1;
        }

        capacity *= 2;
        RF_DEBUG("route array full; increasing capacity to=%zu\n", capacity);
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

    /* Display the table header and each route collected from the kernel. */
    RF_DEBUG("retrieved %zu IPv4 routes\n", count);
    display4_header();
    for (size_t index = 0; index < count; index++) {
        if (display4_route(&routes[index]) != 0) {
            free(routes);
            return -1;
        }
    }

    free(routes);
    RF_DEBUG("route array released\n");
    return 0;
}
