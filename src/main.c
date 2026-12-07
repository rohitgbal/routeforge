#include "route4.h"

#include "debug.h"

#include <stdio.h>
#include <string.h>

#ifndef ROUTEFORGE_VERSION
#define ROUTEFORGE_VERSION "unknown"
#endif

/* Print command-line usage and describe supported options. */
static void print_help(const char *program)
{
    printf("Usage: %s [OPTION]\n", program);
    printf("  -4, --ipv4    Show the kernel IPv4 routing table (default)\n");
    printf("  -h, --help    Show this help\n");
    printf("  -V, --version Show version information\n");
    printf("  -6, --ipv6    IPv6 support is future work\n");
    printf("  -a, --all     IPv6 support is future work\n");
}

/* Select the requested command-line action and return its exit status. */
int main(int argc, char **argv)
{
    RF_DEBUG("starting: argc=%d\n", argc);
    for (int i = 0; i < argc; i++) {
        RF_DEBUG("argv[%d]=%s\n", i, argv[i]);
    }

    if (argc == 2 &&
        (strcmp(argv[1], "-V") == 0 || strcmp(argv[1], "--version") == 0)) {
        RF_DEBUG("selected version command\n");
        printf("RouteForge %s\n", ROUTEFORGE_VERSION);
        return 0;
    }

    if (argc == 1 ||
        (argc == 2 && (strcmp(argv[1], "-4") == 0 ||
                       strcmp(argv[1], "--ipv4") == 0))) {
        RF_DEBUG("selected IPv4 route display command\n");
        return route4_print() == 0 ? 0 : 1;
    }

    if (argc == 2 &&
        (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        RF_DEBUG("selected help command\n");
        print_help(argv[0]);
        return 0;
    }

    if (argc == 2 &&
        (strcmp(argv[1], "-6") == 0 || strcmp(argv[1], "--ipv6") == 0 ||
         strcmp(argv[1], "-a") == 0 || strcmp(argv[1], "--all") == 0)) {
        RF_DEBUG("selected unimplemented IPv6 command\n");
        puts("IPv6 support is future work.");
        return 0;
    }

    /* Reject unknown options, print them to stderr, and show usage. */
    RF_DEBUG("rejecting unsupported option combination\n");
    fprintf(stderr, "Unknown option or combination:");
    for (int i = 1; i < argc; i++) {
        fprintf(stderr, " %s", argv[i]);
    }
    fprintf(stderr, "\n");
    print_help(argv[0]);
    return 2;
}
