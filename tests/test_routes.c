#include <assert.h>
#include <stdio.h>

#include "route_types.h"

int main(void)
{
    struct route_list routes = {0};

    assert(routes.routes == NULL);
    assert(routes.count == 0);
    assert(routes.capacity == 0);

    puts("RouteForge basic structure tests passed.");
    return 0;
}
