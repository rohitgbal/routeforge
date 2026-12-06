#include "get4.h"

#include <stdio.h>

FILE *get4_open_table(void)
{
    return fopen(IPV4_ROUTE_TABLE, "r");
}

int get4_next_line(FILE *table, char *line, size_t line_size)
{
    if (table == NULL || line == NULL) {
        return -1;
    }

    if (fgets(line, (int)line_size, table) == NULL) {
        return ferror(table) ? -1 : 0;
    }

    return 1;
}
