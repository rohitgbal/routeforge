#include <stdio.h>
#include <string.h>
#include "route_discovery.h"

void route_filter_family(struct route_list *list, int family)
{
    if (!list)
        return;

    size_t kept = 0;

    for (size_t i = 0; i < list->count; i++) {
        if (list->routes[i].family == family)
            list->routes[kept++] = list->routes[i];
    }

    list->count = kept;
    printf("kept %zu routes for family %d\n", kept, family);
}