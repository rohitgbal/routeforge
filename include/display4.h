#ifndef ROUTEFORGE_DISPLAY4_H
#define ROUTEFORGE_DISPLAY4_H

#include "route4.h"

/* Print the IPv4 route-table column headings. */
void display4_header(void);

/* Print one formatted route; return nonzero if input or formatting is invalid. */
int display4_route(const struct route4 *route);

#endif
