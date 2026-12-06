#include "route4.h"

#include <arpa/inet.h>
#include <stdio.h>

#define IPV4_ROUTE_TABLE "/proc/net/route"

static int print_ipv4_address(unsigned long address, char *text, size_t text_size)
{
    struct in_addr addr;

    addr.s_addr = (uint32_t)address;
    return inet_ntop(AF_INET, &addr, text, text_size) == NULL ? -1 : 0;
}

int route4_print(void)
{
    FILE *table = fopen(IPV4_ROUTE_TABLE, "r");
    char line[512];

    if (table == NULL) {
        perror(IPV4_ROUTE_TABLE);
        return -1;
    }

    if (fgets(line, sizeof(line), table) == NULL) {
        fprintf(stderr, "Could not read %s\n", IPV4_ROUTE_TABLE);
        fclose(table);
        return -1;
    }

    puts("Iface      Destination  Gateway      Genmask        Flags Metric");

    while (fgets(line, sizeof(line), table) != NULL) {
        char iface[64];
        unsigned long destination;
        unsigned long gateway;
        unsigned long flags;
        unsigned long metric;
        unsigned long mask;
        char destination_text[INET_ADDRSTRLEN];
        char gateway_text[INET_ADDRSTRLEN];
        char mask_text[INET_ADDRSTRLEN];

        int fields = sscanf(line, "%63s %lx %lx %lx %*u %*u %lu %lx",
                            iface, &destination, &gateway, &flags,
                            &metric, &mask);

        if (fields != 6) {
            fprintf(stderr, "Skipping malformed route entry\n");
            continue;
        }

        if (print_ipv4_address(destination, destination_text,
                               sizeof(destination_text)) == -1 ||
            print_ipv4_address(gateway, gateway_text,
                               sizeof(gateway_text)) == -1 ||
            print_ipv4_address(mask, mask_text, sizeof(mask_text)) == -1) {
            fprintf(stderr, "Could not format an IPv4 route address\n");
            fclose(table);
            return -1;
        }

        printf("%-10s %-12s %-12s %-14s 0x%lx %lu\n",
               iface, destination_text, gateway_text, mask_text,
               flags, metric);
    }

    if (ferror(table)) {
        perror(IPV4_ROUTE_TABLE);
        fclose(table);
        return -1;
    }

    fclose(table);
    return 0;
}
