#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>

#include "routeforge.h"
#include "route_types.h"
#include "route_discovery.h"
#include "route_display.h"

int main(void)
{
    const struct {
        int family;
        const char *name;
    } address_families[] = {
        { AF_INET, "IPv4" },
        { AF_INET6, "IPv6" }
    };

    for (size_t i = 0;
         i < sizeof(address_families) / sizeof(address_families[0]);
         i++) {
        struct route_list routes = {0};

        printf("Discovering %s routes...\n", address_families[i].name);

        if (route_discover(address_families[i].family, &routes) < 0) {
            perror("Route discovery");
            route_list_free(&routes);
            return EXIT_FAILURE;
        }

        route_display(&routes);
        route_list_free(&routes);
    }

    return EXIT_SUCCESS;
}
