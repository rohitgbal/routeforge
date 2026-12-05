#include <stdio.h>
#include <arpa/inet.h>
#include <net/if.h>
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
        char interface[IF_NAMESIZE];

        /* Show gateway-based, unicast routes from the main table. */
        if (!(route->address_flags & ROUTE_HAS_GATEWAY) ||
            route->table != RT_TABLE_MAIN ||
            route->route_type != RTN_UNICAST)
            continue;

        if (!inet_ntop(route->family, route->destination,
                       destination, sizeof(destination)) ||
            !inet_ntop(route->family, route->gateway,
                       gateway, sizeof(gateway)))
            continue;

        if (route->ifindex == 0)
            snprintf(interface, sizeof(interface), "-");
        else if (!if_indextoname(route->ifindex, interface))
            snprintf(interface, sizeof(interface), "?");

        printf("%-39s%-2u %-42s %-16s %-8u %-8u\n",
               destination,
               route->prefix_len,
               gateway,
               interface,
               route->metric,
               route->table);
        displayed++;
    }

    if (displayed == 0)
        puts("No gateway routes found in the main table.");
}
