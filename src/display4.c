#include "display4.h"

#include "route4.h"

#include <arpa/inet.h>
#include <stdio.h>

void display4_header(void)
{
    puts("Iface      Destination  Gateway      Genmask        Flags Metric");
}

int display4_route(const struct route4 *route)
{
    char destination_text[INET_ADDRSTRLEN];
    char gateway_text[INET_ADDRSTRLEN];
    char mask_text[INET_ADDRSTRLEN];

    if (route == NULL) {
        return -1;
    }

    if (route4_format_address(route->destination, destination_text,
                              sizeof(destination_text)) == -1 ||
        route4_format_address(route->gateway, gateway_text,
                              sizeof(gateway_text)) == -1 ||
        route4_format_address(route->mask, mask_text,
                              sizeof(mask_text)) == -1) {
        fprintf(stderr, "Could not format an IPv4 route address\n");
        return -1;
    }

    printf("%-10s %-12s %-12s %-14s 0x%lx %lu\n",
           route->iface, destination_text, gateway_text, mask_text,
           (unsigned long)route->flags, (unsigned long)route->metric);
    return 0;
}
