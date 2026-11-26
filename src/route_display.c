#include <stdio.h>

#include "route_display.h"

void route_display(const struct route_list *list)
{
    if (list == NULL)
        return;

    printf("Routes discovered: %zu\n", list->count);
}
