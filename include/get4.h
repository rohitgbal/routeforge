#ifndef ROUTEFORGE_GET4_H
#define ROUTEFORGE_GET4_H

#include "route4.h"

#include <stddef.h>

/* Read up to capacity IPv4 routes from the kernel; set count on success. */
int get4_routes(struct route4 *routes, size_t capacity, size_t *count);

#endif
