#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "route_discovery.h"

int route_list_add(struct route_list *list, const struct ip_route *route)
{
    if (!list || !route)
        return -EINVAL;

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

    list->routes[list->count++] = *route;
    return 0;
}

void route_list_free(struct route_list *list)
{
    if (!list)
        return;

    free(list->routes);
    memset(list, 0, sizeof(*list));
}