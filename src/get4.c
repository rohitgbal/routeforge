#include "get4.h"

#include <arpa/inet.h>
#include <errno.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <net/if.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define GET4_BUFFER_SIZE 8192

static int copy_attribute(void *destination, size_t destination_size,
                          const struct rtattr *attribute)
{
    size_t payload_size = (size_t)RTA_PAYLOAD(attribute);

    if (payload_size < destination_size) {
        errno = EPROTO;
        return -1;
    }
    memcpy(destination, RTA_DATA(attribute), destination_size);
    return 0;
}

int get4_routes(struct route4 *routes, size_t capacity, size_t *count)
{
    struct {
        struct nlmsghdr header;
        struct rtmsg route;
    } request;
    unsigned char buffer[GET4_BUFFER_SIZE];
    struct sockaddr_nl kernel = {0};
    int socket_fd;
    unsigned int sequence = (unsigned int)getpid();

    if (routes == NULL || count == NULL || capacity == 0) {
        errno = EINVAL;
        return -1;
    }

    *count = 0;
    socket_fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (socket_fd < 0) {
        return -1;
    }

    memset(&request, 0, sizeof(request));
    request.header.nlmsg_len = NLMSG_LENGTH(sizeof(request.route));
    request.header.nlmsg_type = RTM_GETROUTE;
    request.header.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    request.header.nlmsg_seq = sequence;
    request.route.rtm_family = AF_INET;
    request.route.rtm_table = RT_TABLE_MAIN;
    kernel.nl_family = AF_NETLINK;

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
        for (message = (struct nlmsghdr *)buffer;
             NLMSG_OK(message, remaining);
             message = NLMSG_NEXT(message, remaining)) {
            struct rtmsg *route;
            struct rtattr *attribute;
            int attribute_length;
            struct route4 parsed = {0};

            if (message->nlmsg_seq != sequence) {
                continue;
            }
            if (message->nlmsg_type == NLMSG_DONE) {
                close(socket_fd);
                return 0;
            }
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
                    close(socket_fd);
                    errno = saved_errno;
                }
                return -1;
            }
            if (message->nlmsg_type != RTM_NEWROUTE ||
                NLMSG_PAYLOAD(message, 0) < sizeof(*route)) {
                continue;
            }

            route = (struct rtmsg *)NLMSG_DATA(message);
            if (route->rtm_family != AF_INET || route->rtm_dst_len > 32 ||
                route->rtm_table != RT_TABLE_MAIN) {
                continue;
            }
            if (*count >= capacity) {
                close(socket_fd);
                errno = ENOBUFS;
                return -1;
            }

            attribute = RTM_RTA(route);
            attribute_length = RTM_PAYLOAD(message);
            for (; RTA_OK(attribute, attribute_length);
                 attribute = RTA_NEXT(attribute, attribute_length)) {
                uint32_t value;

                switch (attribute->rta_type) {
                case RTA_DST:
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    parsed.destination = value;
                    break;
                case RTA_GATEWAY:
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    parsed.gateway = value;
                    break;
                case RTA_OIF:
                    if (copy_attribute(&value, sizeof(value), attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    if (if_indextoname(value, parsed.iface) == NULL) {
                        parsed.iface[0] = '\0';
                    }
                    break;
                case RTA_PRIORITY:
                    if (copy_attribute(&parsed.metric, sizeof(parsed.metric),
                                       attribute) < 0) {
                        close(socket_fd);
                        return -1;
                    }
                    break;
                default:
                    break;
                }
            }

            parsed.mask = route->rtm_dst_len == 0
                              ? 0
                              : htonl(UINT32_MAX << (32 - route->rtm_dst_len));
            parsed.flags = route->rtm_flags;
            routes[(*count)++] = parsed;
        }

        if (remaining != 0) {
            close(socket_fd);
            errno = EPROTO;
            return -1;
        }
    }
}
