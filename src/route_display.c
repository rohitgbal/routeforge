#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <linux/rtnetlink.h>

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

    size_t displayed = 0;

    for (size_t i = 0; i < list->count; i++) {
        const struct ip_route *route = &list->routes[i];
        char destination[INET6_ADDRSTRLEN];
        char gateway[INET6_ADDRSTRLEN];

        /* Restrict output to gateway-based, unicast routes in the main table. */
        if (!route->has_gateway ||
            route->table != RT_TABLE_MAIN ||
            route->route_type != RTN_UNICAST)
            continue;

        if (!inet_ntop(route->family, route->destination,
                       destination, sizeof(destination))) {
            continue;
        }

        if (!inet_ntop(route->family, route->gateway,
                       gateway, sizeof(gateway))) {
            continue;
        }

        printf("%-39s%-2u %-42s %-16s %-8u %-8u\n",
               destination,
               route->prefix_len,
               gateway,
               route->interface,
               route->metric,
               route->table);

        displayed++;
    }

    if (displayed == 0)
        puts("No gateway routes found in the main table.");
}
