#include "route_discovery.h"

void route_filter_family(struct route_list *list, int family)
{
    if (!list || (family != AF_INET && family != AF_INET6))
        return;

    size_t kept = 0;
    for (size_t i = 0; i < list->count; i++) {
        if (list->routes[i].family == family) {
            if (kept != i)
                list->routes[kept] = list->routes[i];
            kept++;
        }
    }

    list->count = kept;
}
