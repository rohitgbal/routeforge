#ifndef ROUTEFORGE_GET4_H
#define ROUTEFORGE_GET4_H

#include <stdio.h>

#define IPV4_ROUTE_TABLE "/proc/net/route"

FILE *get4_open_table(void);
int get4_next_line(FILE *table, char *line, size_t line_size);

#endif
