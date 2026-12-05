#ifndef ROUTEFORGE_ROUTE_DISCOVERY_H
#define ROUTEFORGE_ROUTE_DISCOVERY_H

#include "route_types.h"

/* Read routes for AF_INET or AF_INET6 into list. Returns 0 on success. */
int route_discover(int family, struct route_list *list);
void route_list_free(struct route_list *list);
int route_list_add(struct route_list *list, const struct ip_route *route);
void route_filter_family(struct route_list *list, int family);
#endif
