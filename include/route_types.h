#ifndef ROUTEFORGE_ROUTE_TYPES_H
#define ROUTEFORGE_ROUTE_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <net/if.h>
#include <sys/socket.h>

struct ip_route {
    int family;                 /* AF_INET or AF_INET6 */
    uint8_t destination[16];    /* Network address in network byte order */
    uint8_t prefix_len;         /* CIDR prefix length */
    uint8_t gateway[16];        /* Gateway in network byte order */
    bool has_gateway;
    uint8_t source[16];         /* Preferred source address */
    bool has_source;
    uint32_t table;
    uint32_t metric;
    uint32_t ifindex;
    uint32_t flags;             /* RTM_F_* route flags */
    uint8_t route_type;
    uint8_t scope;
    uint8_t protocol;
    char interface[IF_NAMESIZE];
};

struct route_list {
    struct ip_route *routes;
    size_t count;
    size_t capacity;
};

#endif
