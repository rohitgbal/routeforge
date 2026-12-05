#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

#include "route_discovery.h"

static void test_route_list_growth_and_filter(void)
{
    struct route_list routes = {0};

    assert(route_list_add(NULL, NULL) < 0);
    for (size_t i = 0; i < 40; i++) {
        struct ip_route route = {
            .family = (i % 2 == 0) ? AF_INET : AF_INET6,
            .prefix_len = (i % 2 == 0) ? 24 : 64,
            .table = 254
        };
        route.destination[0] = (uint8_t)i;
        assert(route_list_add(&routes, &route) == 0);
    }

    assert(routes.count == 40);
    assert(routes.capacity >= routes.count);
    assert(routes.routes[0].destination[0] == 0);
    assert(routes.routes[39].destination[0] == 39);

    route_filter_family(&routes, AF_INET6);
    assert(routes.count == 20);
    for (size_t i = 0; i < routes.count; i++)
        assert(routes.routes[i].family == AF_INET6);

    route_filter_family(&routes, AF_UNSPEC);
    assert(routes.count == 20);

    route_list_free(&routes);
    assert(routes.routes == NULL);
    assert(routes.count == 0);
    assert(routes.capacity == 0);
}

static void test_route_flags_and_zero_initialization(void)
{
    struct ip_route route = {0};

    assert(route.address_flags == 0);
    assert(!(route.address_flags & ROUTE_HAS_GATEWAY));
    route.address_flags |= ROUTE_HAS_GATEWAY;
    assert(route.address_flags & ROUTE_HAS_GATEWAY);
}

int main(void)
{
    test_route_list_growth_and_filter();
    test_route_flags_and_zero_initialization();
    puts("RouteForge route structure tests passed.");
    return 0;
}
