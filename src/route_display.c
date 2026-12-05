
#include <stdio.h>
#include <arpa/inet.h>

#include "route_display.h"

void route_display(const struct route_list *list)
{
    char destination[INET6_ADDRSTRLEN];
    char gateway[INET6_ADDRSTRLEN];

    if (!list)
        return;

    printf("\n%-24s %-24s %-10s %-8s %-8s\n",
           "DESTINATION",
           "GATEWAY",
           "INTERFACE",
           "METRIC",
           "TABLE");
printf("%zu",list->count);
    
    printf("--------------------------------------------------------------------------\n");

    for (size_t i = 0; i < list->count; i++) {
        const struct ip_route *route = &list->routes[i];

        if (!inet_ntop(route->family, route->destination,
                       destination, sizeof(destination)))
            continue;

        if (route->has_gateway) {
            if (!inet_ntop(route->family, route->gateway,
                           gateway, sizeof(gateway)))
                snprintf(gateway, sizeof(gateway), "-");
        } else {
            snprintf(gateway, sizeof(gateway), "-");
        }

        printf("%s/%u\t%-24s %-10s %-8u %-8u\n",
               destination,
               route->prefix_len,
               gateway,
               route->interface,
               route->metric,
               route->table);
    }
}

