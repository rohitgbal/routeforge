#include "get4.h"

#include <arpa/inet.h>
#include <errno.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <net/if.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define GET4_BUFFER_SIZE 8192

#ifdef ROUTEFORGE_DEBUG
#define DEBUG_PRINT(...) fprintf(stderr, __VA_ARGS__)
#else
#define DEBUG_PRINT(...) ((void)0)
#endif

/* Copy a fixed-size rtnetlink attribute payload into a caller buffer. */
static int copy_attribute(void *destination, size_t destination_size,
                          const struct rtattr *attribute)
{
    size_t payload_size = (size_t)RTA_PAYLOAD(attribute);

    /* Reject truncated or malformed attributes before reading their data. */
    if (payload_size < destination_size) {
        errno = EPROTO;
        return -1;
    }

    /* Copy only the requested field, not the rest of the attribute payload. */
    memcpy(destination, RTA_DATA(attribute), destination_size);
    return 0;
}

/* Read IPv4 routes from the kernel's main routing table via NETLINK_ROUTE. */
int get4_routes(struct route4 *routes, size_t capacity, size_t *count)
{
    /* The request contains a netlink header and an IPv4 route filter. */
    struct {
        struct nlmsghdr header;
        struct rtmsg route;
    } request;

    unsigned char buffer[GET4_BUFFER_SIZE];
    struct sockaddr_nl kernel = {0};
    int socket_fd;

    /* A unique sequence number distinguishes this dump from other netlink traffic. */
    unsigned int sequence = (unsigned int)getpid();

    if (routes == NULL || count == NULL || capacity == 0) {
        errno = EINVAL;
        return -1;
    }

    *count = 0;

    /* This socket communicates directly with the Linux routing subsystem. */
    socket_fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (socket_fd < 0) {
        return -1;
    }

    memset(&request, 0, sizeof(request));
    request.header.nlmsg_len = NLMSG_LENGTH(sizeof(request.route));

    /* RTM_GETROUTE starts a route query; NLM_F_DUMP asks for all routes. */
    request.header.nlmsg_type = RTM_GETROUTE;
    request.header.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    request.header.nlmsg_seq = sequence;

    /* Limit the dump to IPv4 routes in the kernel's main routing table. */
    request.route.rtm_family = AF_INET;
    request.route.rtm_table = RT_TABLE_MAIN;

    kernel.nl_family = AF_NETLINK;

    DEBUG_PRINT("[get4] request: type=%u family=%u table=%u flags=0x%x seq=%u\n",
                (unsigned int)request.header.nlmsg_type,
                (unsigned int)request.route.rtm_family,
                (unsigned int)request.route.rtm_table,
                (unsigned int)request.header.nlmsg_flags, sequence);

    /* Send the route-dump request to the kernel. */
    if (sendto(socket_fd, &request, request.header.nlmsg_len, 0,
               (struct sockaddr *)&kernel, sizeof(kernel)) < 0) {
        int saved_errno = errno;
        close(socket_fd);
        errno = saved_errno;
        return -1;
    }

    for (;;) {
        ssize_t received = recv(socket_fd, buffer, sizeof(buffer), 0);
        struct nlmsghdr *message;
        int remaining;

        if (received < 0) {
            if (errno == EINTR) {
                continue;
            }

            {
                int saved_errno = errno;
                close(socket_fd);
                errno = saved_errno;
            }
            return -1;
        }

        if (received == 0) {
            close(socket_fd);
            errno = EIO;
            return -1;
        }

        remaining = (int)received;

        /* A receive buffer can contain multiple nlmsghdr route messages. */
        for (message = (struct nlmsghdr *)buffer;
             NLMSG_OK(message, remaining);
             message = NLMSG_NEXT(message, remaining)) {
            struct rtmsg *route;
            struct rtattr *attribute;
            int attribute_length;
            struct route4 parsed = {0};

            DEBUG_PRINT("[get4] message: type=%u length=%u payload=%u seq=%u\n",
                        (unsigned int)message->nlmsg_type,
                        (unsigned int)message->nlmsg_len,
                        (unsigned int)NLMSG_PAYLOAD(message, 0),
                        (unsigned int)message->nlmsg_seq);

            /* Ignore responses that do not belong to this dump request. */
            if (message->nlmsg_seq != sequence) {
                continue;
            }

            /* NLMSG_DONE marks the successful end of the route dump. */
            if (message->nlmsg_type == NLMSG_DONE) {
                DEBUG_PRINT("[get4] route dump complete: count=%zu\n", *count);
                close(socket_fd);
                return 0;
            }

            /* NLMSG_ERROR reports either a kernel error or an acknowledgment. */
            if (message->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *error;

                if (NLMSG_PAYLOAD(message, 0) < sizeof(*error)) {
                    close(socket_fd);
                    errno = EPROTO;
                    return -1;
                }

                error = (struct nlmsgerr *)NLMSG_DATA(message);

                if (error->error == 0) {
                    continue;
                }

                {
                    int saved_errno = -error->error;
                    DEBUG_PRINT("[get4] kernel error: %d\n", error->error);
                    close(socket_fd);
                    errno = saved_errno;
                }
                return -1;
            }

            /* Process only RTM_NEWROUTE messages that contain an rtmsg. */
            if (message->nlmsg_type != RTM_NEWROUTE ||
                NLMSG_PAYLOAD(message, 0) < sizeof(*route)) {
                continue;
            }

            route = (struct rtmsg *)NLMSG_DATA(message);

            /* Keep only IPv4 main-table routes with valid prefix lengths. */
            if (route->rtm_family != AF_INET || route->rtm_dst_len > 32 ||
                route->rtm_table != RT_TABLE_MAIN) {
                DEBUG_PRINT("[get4] ignored route: family=%u prefix=%u table=%u\n",
                            (unsigned int)route->rtm_family,
                            (unsigned int)route->rtm_dst_len,
                            (unsigned int)route->rtm_table);
                continue;
            }

            /* ENOBUFS tells the caller to grow the route array and retry. */
            if (*count >= capacity) {
                close(socket_fd);
                errno = ENOBUFS;
                return -1;
            }

            DEBUG_PRINT("[get4] route: family=%u prefix=%u table=%u protocol=%u scope=%u type=%u flags=0x%x\n",
                        (unsigned int)route->rtm_family,
                        (unsigned int)route->rtm_dst_len,
                        (unsigned int)route->rtm_table,
                        (unsigned int)route->rtm_protocol,
                        (unsigned int)route->rtm_scope,
                        (unsigned int)route->rtm_type,
                        (unsigned int)route->rtm_flags);

            /* Attributes follow rtmsg and describe destination, gateway, etc. */
            attribute = RTM_RTA(route);
            attribute_length = RTM_PAYLOAD(message);

            for (; RTA_OK(attribute, attribute_length);
                 attribute = RTA_NEXT(attribute, attribute_length)) {
                uint32_t value;

                DEBUG_PRINT("[get4] attribute: type=%u length=%u payload=%u\n",
                            (unsigned int)attribute->rta_type,
                            (unsigned int)attribute->rta_len,
                            (unsigned int)RTA_PAYLOAD(attribute));

                switch (attribute->rta_type) {
                case RTA_DST:
                    /* Destination network address, such as 192.168.8.0. */
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    parsed.destination = value;
                    DEBUG_PRINT("[get4] destination=0x%08x\n",
                                (unsigned int)value);
                    break;

                case RTA_GATEWAY:
                    /* Next-hop address; absent for directly connected routes. */
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    parsed.gateway = value;
                    DEBUG_PRINT("[get4] gateway=0x%08x\n",
                                (unsigned int)value);
                    break;

                case RTA_OIF:
                    /* Output interface index, converted to a Linux interface name. */
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    if (if_indextoname(value, parsed.iface) == NULL) {
                        parsed.iface[0] = '\0';
                    }
                    DEBUG_PRINT("[get4] interface_index=%u interface=%s\n",
                                (unsigned int)value, parsed.iface);
                    break;

                case RTA_PRIORITY:
                    /* Route metric used to select between competing routes. */
                    if (copy_attribute(&parsed.metric, sizeof(parsed.metric),
                                       attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    DEBUG_PRINT("[get4] metric=%u\n",
                                (unsigned int)parsed.metric);
                    break;

                default:
                    /* Unneeded kernel route attributes are ignored. */
                    break;
                }
            }

            /* Convert the kernel prefix length into an IPv4 netmask. */
            parsed.mask = route->rtm_dst_len == 0
                              ? 0
                              : htonl(UINT32_MAX << (32 - route->rtm_dst_len));

            parsed.flags = route->rtm_flags;

            DEBUG_PRINT("[get4] parsed: iface=%s destination=0x%08x gateway=0x%08x flags=0x%x metric=%u mask=0x%08x\n",
                        parsed.iface,
                        (unsigned int)parsed.destination,
                        (unsigned int)parsed.gateway,
                        (unsigned int)parsed.flags,
                        (unsigned int)parsed.metric,
                        (unsigned int)parsed.mask);

            /* Append the completed route and advance the route count. */
            routes[(*count)++] = parsed;
        }

        /* A nonzero remainder indicates a truncated or malformed netlink message. */
        if (remaining != 0) {
            close(socket_fd);
            errno = EPROTO;
            return -1;
        }
    }
}
