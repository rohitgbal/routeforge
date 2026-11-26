#include <errno.h>
#include <stdlib.h>

#include "route_discovery.h"

/* TODO: Implement RTM_GETROUTE Netlink dump in the next development step. */
int route_discover(int family, struct route_list *list)
{
    if (list == NULL || (family != AF_INET && family != AF_INET6)) {
        errno = EINVAL;
        return -1;
    }

    errno = ENOSYS;
    return -1;
}

void route_list_free(struct route_list *list)
{
    if (list == NULL)
        return;

    free(list->routes);
    list->routes = NULL;
    list->count = 0;
    list->capacity = 0;
}
