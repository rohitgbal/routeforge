#include <stdio.h>
#include <string.h>

static void print_help(const char *program)
{
    printf("Usage: %s [OPTION]\n", program);
    printf("  -4, --ipv4    Use IPv4 (default)\n");
    printf("  -6, --ipv6    Use IPv6\n");
    printf("  -a, --all     Use IPv4 and IPv6\n");
    printf("  -h, --help    Show this help\n");
}

int main(int argc, char **argv)
{
    if (argc == 1) {
        puts("IPv4");
        return 0;
    }

    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        print_help(argv[0]);
        return 0;
    }

    if (argc == 2 && (strcmp(argv[1], "-4") == 0 || strcmp(argv[1], "--ipv4") == 0)) {
        puts("IPv4");
        return 0;
    }

    if (argc == 2 && (strcmp(argv[1], "-6") == 0 || strcmp(argv[1], "--ipv6") == 0)) {
        puts("IPv6");
        return 0;
    }

    if (argc == 2 && (strcmp(argv[1], "-a") == 0 || strcmp(argv[1], "--all") == 0)) {
        puts("IPv4 and IPv6");
        return 0;
    }

    fprintf(stderr, "Unknown option: %s\n", argv[1]);
    print_help(argv[0]);
    return 1;
}
