#include "display4.h"

#include "debug.h"
#include "route4.h"

#include <arpa/inet.h>
#include <stdio.h>

/* Print the column labels used by the IPv4 route table. */
void display4_header(void)
{
    RF_DEBUG("displaying IPv4 route table header\n");
    puts("Iface      Destination  Gateway      Genmask        Flags Metric");
}

/* Format and print one route; return -1 for invalid input or format errors. */
int display4_route(const struct route4 *route)
{
    char destination_text[INET_ADDRSTRLEN];
    char gateway_text[INET_ADDRSTRLEN];
    char mask_text[INET_ADDRSTRLEN];

    if (route == NULL) {
        RF_DEBUG("display4_route received a null route\n");
        return -1;
    }

    /* Convert stored IPv4 values to printable dotted-decimal strings. */
    if (route4_format_address(route->destination, destination_text,
                              sizeof(destination_text)) == -1 ||
        route4_format_address(route->gateway, gateway_text,
                              sizeof(gateway_text)) == -1 ||
        route4_format_address(route->mask, mask_text,
                              sizeof(mask_text)) == -1) {
        RF_DEBUG("failed to format route addresses\n");
        fprintf(stderr, "Could not format an IPv4 route address\n");
        return -1;
    }

    RF_DEBUG("printing route: iface=%s destination=%s gateway=%s mask=%s flags=0x%lx metric=%lu\n",
             route->iface, destination_text, gateway_text, mask_text,
             (unsigned long)route->flags, (unsigned long)route->metric);
    printf("%-10s %-12s %-12s %-14s 0x%lx %lu\n",
           route->iface, destination_text, gateway_text, mask_text,
           (unsigned long)route->flags, (unsigned long)route->metric);
    return 0;
}
