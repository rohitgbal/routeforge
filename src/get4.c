#include "get4.h"

#include <arpa/inet.h>
#include <errno.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <stddef.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define GET4_BUFFER_SIZE 8192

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

    if (routes == NULL || count == NULL) {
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
        close(socket_fd);
        return -1;
    }

    for (;;) {
        ssize_t received = recv(socket_fd, buffer, sizeof(buffer), 0);
        struct nlmsghdr *message;

        if (received < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(socket_fd);
            return -1;
        }

        for (message = (struct nlmsghdr *)buffer;
             NLMSG_OK(message, (size_t)received);
             message = NLMSG_NEXT(message, received)) {
            struct rtmsg *route;
            struct rtattr *attribute;
            size_t attribute_length;

            if (message->nlmsg_seq != sequence) {
                continue;
            }
            if (message->nlmsg_type == NLMSG_DONE) {
                close(socket_fd);
                return 0;
            }
            if (message->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *error = (struct nlmsgerr *)NLMSG_DATA(message);
                if (error->error == 0) {
                    continue;
                }
                errno = -error->error;
                close(socket_fd);
                return -1;
            }
            if (message->nlmsg_type != RTM_NEWROUTE) {
                continue;
            }

            route = (struct rtmsg *)NLMSG_DATA(message);
            if (route->rtm_family != AF_INET || route->rtm_table != RT_TABLE_MAIN) {
                continue;
            }

            if (*count >= capacity) {
                errno = ENOBUFS;
                close(socket_fd);
                return -1;
            }

            memset(&routes[*count], 0, sizeof(routes[*count]));
            attribute = RTM_RTA(route);
            attribute_length = RTM_PAYLOAD(message);

            for (; RTA_OK(attribute, attribute_length);
                 attribute = RTA_NEXT(attribute, attribute_length)) {
                switch (attribute->rta_type) {
                case RTA_DST:
                    routes[*count].destination = *(uint32_t *)RTA_DATA(attribute);
                    routes[*count].mask = route->rtm_dst_len == 0
                                              ? 0
                                              : htonl(UINT32_MAX << (32 - route->rtm_dst_len));
                    break;
                case RTA_GATEWAY:
                    routes[*count].gateway = *(uint32_t *)RTA_DATA(attribute);
                    break;
                case RTA_OIF:
                    if_indextoname(*(int *)RTA_DATA(attribute), routes[*count].iface);
                    break;
                case RTA_PRIORITY:
                    routes[*count].metric = *(uint32_t *)RTA_DATA(attribute);
                    break;
                default:
                    break;
                }
            }

            routes[*count].flags = route->rtm_flags;
            (*count)++;
        }
    }
}
