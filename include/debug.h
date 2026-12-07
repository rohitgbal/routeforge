#ifndef ROUTEFORGE_DEBUG_H
#define ROUTEFORGE_DEBUG_H

#include <stdio.h>

/* Write diagnostic messages to stderr only in debug builds. */
#ifdef ROUTEFORGE_DEBUG
#define RF_DEBUG(...) fprintf(stderr, "[routeforge] " __VA_ARGS__)
#else
#define RF_DEBUG(...) ((void)0)
#endif

#endif
