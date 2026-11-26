#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>

#include "routeforge.h"
#include "route_types.h"
#include "route_discovery.h"
#include "route_display.h"

int main(void)
{
    struct route_list routes = {0};

    printf("%s version %s\n\n", ROUTEFORGE_NAME, ROUTEFORGE_VERSION);
    puts("Discovering IPv4 routes...");

    if (route_discover(AF_INET, &routes) < 0) {
        perror("Route discovery");
        route_list_free(&routes);
        return EXIT_FAILURE;
    }

    route_display(&routes);
    route_list_free(&routes);
    return EXIT_SUCCESS;
}
