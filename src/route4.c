#include "route4.h"

#include "get4.h"
#include "display4.h"

#include <arpa/inet.h>
#include <stdio.h>

int route4_parse(const char *line, struct route4 *route)
{
    unsigned long destination;
    unsigned long gateway;
    unsigned long flags;
    unsigned long metric;
    unsigned long mask;

    if (line == NULL || route == NULL) {
        return -1;
    }

    if (sscanf(line, "%63s %lx %lx %lx %*u %*u %lu %lx",
               route->iface, &destination, &gateway, &flags,
               &metric, &mask) != 6) {
        return 0;
    }

    route->destination = (uint32_t)destination;
    route->gateway = (uint32_t)gateway;
    route->flags = (uint32_t)flags;
    route->metric = (uint32_t)metric;
    route->mask = (uint32_t)mask;
    return 1;
}

int route4_format_address(uint32_t address, char *text, size_t text_size)
{
    struct in_addr addr;

    addr.s_addr = address;
    return inet_ntop(AF_INET, &addr, text, text_size) == NULL ? -1 : 0;
}

int route4_print(void)
{
    FILE *table = get4_open_table();
    char line[512];

    if (table == NULL) {
        perror(IPV4_ROUTE_TABLE);
        return -1;
    }

    if (get4_next_line(table, line, sizeof(line)) != 1) {
        fprintf(stderr, "Could not read %s\n", IPV4_ROUTE_TABLE);
        fclose(table);
        return -1;
    }

    display4_header();

    for (;;) {
        struct route4 route;
        int status = get4_next_line(table, line, sizeof(line));

        if (status == 0) {
            break;
        }
        if (status < 0) {
            perror(IPV4_ROUTE_TABLE);
            fclose(table);
            return -1;
        }

        status = route4_parse(line, &route);
        if (status == 0) {
            fprintf(stderr, "Skipping malformed route entry\n");
            continue;
        }
        if (status < 0) {
            fprintf(stderr, "Could not process route entry\n");
            fclose(table);
            return -1;
        }

        if (display4_route(&route) != 0) {
            fclose(table);
            return -1;
        }
    }

    fclose(table);
    return 0;
}
