#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>

#include "route_display.h"

void route_display(const struct route_list *list)
{
    if (!list)
        return;

    printf("\n%-42s %-42s %-16s %-8s %-8s\n",
           "DESTINATION", "GATEWAY", "INTERFACE", "METRIC", "TABLE");
    puts("----------------------------------------------------------------------------------------------------------");

    if (list->count == 0) {
        puts("No routes found.");
        return;
    }

    for (size_t i = 0; i < list->count; i++) {
        const struct ip_route *route = &list->routes[i];
        char destination[INET6_ADDRSTRLEN];
        char gateway[INET6_ADDRSTRLEN];

        if (!inet_ntop(route->family, route->destination,
                       destination, sizeof(destination))) {
            continue;
        }

        if (route->has_gateway &&
            inet_ntop(route->family, route->gateway,
                      gateway, sizeof(gateway))) {
            /* Gateway text is ready for display. */
        } else {
            snprintf(gateway, sizeof(gateway), "-");
        }

        printf("%-39s/%-2u %-42s %-16s %-8u %-8u\n",
               destination,
               route->prefix_len,
               gateway,
               route->interface,
               route->metric,
               route->table);
    }
}