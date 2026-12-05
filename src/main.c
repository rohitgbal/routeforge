<<<<<<< Updated upstream
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
=======
/* src/main.c */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
>>>>>>> Stashed changes
#include <string.h>
#include <sys/socket.h>

#include "route_discovery.h"
#include "route_display.h"

static void print_usage(const char *program)
{
<<<<<<< Updated upstream
    fprintf(stderr, "Usage: %s [--ipv4|--ipv6]\n", program);
=======
    printf("Usage: %s [--ipv4|--ipv6]\n", program);
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
            show_ipv6 = false;
        } else if (strcmp(argv[1], "--ipv6") == 0) {
            show_ipv4 = false;
        } else if (strcmp(argv[1], "--help") == 0 ||
                   strcmp(argv[1], "-h") == 0) {
            print_usage(argv[0]);
            return EXIT_SUCCESS;
=======
            show_ipv4 = true;
            show_ipv6 = false;
        } else if (strcmp(argv[1], "--ipv6") == 0) {
            show_ipv4 = false;
            show_ipv6 = true;
>>>>>>> Stashed changes
        } else {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    const struct {
        int family;
        const char *name;
<<<<<<< Updated upstream
        bool enabled;
    } address_families[] = {
        { AF_INET, "IPv4", show_ipv4 },
        { AF_INET6, "IPv6", show_ipv6 }
    };

    for (size_t i = 0;
         i < sizeof(address_families) / sizeof(address_families[0]);
         i++) {
        if (!address_families[i].enabled)
=======
    } families[] = {
        { AF_INET,  "IPv4" },
        { AF_INET6, "IPv6" }
    };

    for (size_t i = 0; i < sizeof(families) / sizeof(families[0]); i++) {
        if ((families[i].family == AF_INET && !show_ipv4) ||
            (families[i].family == AF_INET6 && !show_ipv6))
>>>>>>> Stashed changes
            continue;

        struct route_list routes = {0};

<<<<<<< Updated upstream
        printf("\nDiscovering %s routes...\n", address_families[i].name);

        int result = route_discover(address_families[i].family, &routes);
=======
        printf("\nDiscovering %s routes...\n", families[i].name);

        int result = route_discover(families[i].family, &routes);

>>>>>>> Stashed changes
        if (result < 0) {
            errno = -result;
            perror("Route discovery");
            route_list_free(&routes);
            return EXIT_FAILURE;
        }

        route_filter_family(&routes, families[i].family);
        route_display(&routes);
        route_list_free(&routes);
    }

    return EXIT_SUCCESS;
}
