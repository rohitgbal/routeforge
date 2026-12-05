<<<<<<< HEAD

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <net/if.h>
#include <sys/socket.h>

#include <linux/netlink.h>
#include <linux/rtnetlink.h>

#include "route_discovery.h"

#define NL_BUFFER_SIZE 32768
#define NETLINK_SEQUENCE 1

static int route_list_add(struct route_list *list,
                          const struct ip_route *route)
{
    // Ensure there is enough capacity in the list to add a new route
    printf("List routes : %zu", list->count);
=======
>>>>>>> 3cb5f7bc30a3e23a74b715f288c9852bfcce70f4
    if (list->count == list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 16;

        if (new_capacity < list->capacity ||
            new_capacity > SIZE_MAX / sizeof(*list->routes))
            return -ENOMEM;

        struct ip_route *new_routes =
            realloc(list->routes, new_capacity * sizeof(*list->routes));

        if (!new_routes)
            return -ENOMEM;

        list->routes = new_routes;
        list->capacity = new_capacity;

        fprintf(stderr, "capacity: %zu, count: %zu\n",
                list->capacity, list->count);
    }