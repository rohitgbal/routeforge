#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#include "routeforge.h"
#include "route_types.h"
#include "route_discovery.h"
#include "route_display.h"

static void print_usage(const char *program)
{
    fprintf(stderr, "Usage: %s [--ipv4|--ipv6]\n", program);
}

int main(int argc, char **argv)
{
    bool show_ipv4 = true;
    bool show_ipv6 = true;

    if (argc > 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        if (strcmp(argv[1], "--ipv4") == 0) {
            show_ipv6 = false;
        } else if (strcmp(argv[1], "--ipv6") == 0) {
            show_ipv4 = false;
        } else if (strcmp(argv[1], "--help") == 0 ||
                   strcmp(argv[1], "-h") == 0) {
            print_usage(argv[0]);
            return EXIT_SUCCESS;
        } else {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    const struct {
        int family;
        const char *name;
        bool enabled;
    } address_families[] = {
        { AF_INET, "IPv4", show_ipv4 },
        { AF_INET6, "IPv6", show_ipv6 }
    };

    for (size_t i = 0;
         i < sizeof(address_families) / sizeof(address_families[0]);
         i++) {
        if (!address_families[i].enabled)
            continue;

        struct route_list routes = {0};

        printf("\nDiscovering %s routes...\n", address_families[i].name);

        int result = route_discover(address_families[i].family, &routes);
        if (result < 0) {
            errno = -result;
            perror("Route discovery");
            route_list_free(&routes);
            return EXIT_FAILURE;
        }

        route_display(&routes);
        route_list_free(&routes);
    }

    return EXIT_SUCCESS;
}
