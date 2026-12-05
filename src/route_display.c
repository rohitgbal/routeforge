#include <stdio.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <linux/rtnetlink.h>

#include "route_display.h"

void route_display(const struct route_list *list)
{
    if (!list)
        return;

    printf("\n%-44s %-40s %-16s %-8s %-8s\n",
           "DESTINATION", "GATEWAY", "INTERFACE", "METRIC", "TABLE");
    puts("--------------------------------------------------------------------------------------------------------------");

    if (list->count == 0) {
        puts("No routes found.");
        return;
    }

    size_t displayed = 0;

    for (size_t i = 0; i < list->count; i++) {
        const struct ip_route *route = &list->routes[i];
        char address[INET6_ADDRSTRLEN];
        char destination[INET6_ADDRSTRLEN + 4];
        char gateway[INET6_ADDRSTRLEN] = "-";
        char interface[IF_NAMESIZE];

        /* Include both gateway and directly connected unicast routes. */
        if (route->table != RT_TABLE_MAIN ||
            route->route_type != RTN_UNICAST)
            continue;

        if (!inet_ntop(route->family, route->destination,
                       address, sizeof(address)))
            continue;

        if (snprintf(destination, sizeof(destination), "%s/%u",
                     address, (unsigned int)route->prefix_len) >=
            (int)sizeof(destination))
            continue;

        if ((route->address_flags & ROUTE_HAS_GATEWAY) &&
            !inet_ntop(route->family, route->gateway,
                       gateway, sizeof(gateway)))
            continue;

        if (route->ifindex == 0)
            snprintf(interface, sizeof(interface), "-");
        else if (!if_indextoname(route->ifindex, interface))
            snprintf(interface, sizeof(interface), "?");

        printf("%-44s %-40s %-16s %-8u %-8u\n",
               destination,
               gateway,
               interface,
               route->metric,
               route->table);
        displayed++;
    }

    if (displayed == 0)
        puts("No unicast routes found in the main table.");
}
