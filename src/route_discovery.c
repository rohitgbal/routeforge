
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <net/if.h>
#include <sys/socket.h>

#include <linux/netlink.h>
#include <linux/rtnetlink.h>

#include "route_discovery.h"

#define NL_BUFFER_SIZE 32768
#define NETLINK_SEQUENCE 1

static int route_list_add(struct route_list *list,
                          const struct ip_route *route)
{
    // Ensure there is enough capacity in the list to add a new route
    printf("List routes : %zu", list->count);
    if (list->count == list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 16;

        if (new_capacity < list->capacity ||
            new_capacity > SIZE_MAX / sizeof(*list->routes))
            return -ENOMEM;

        struct ip_route *new_routes =
            realloc(list->routes, new_capacity * sizeof(*list->routes));

        if (!new_routes)
            return -ENOMEM;

        list->routes = new_routes;
        list->capacity = new_capacity;
    }

    list->routes[list->count++] = *route;
    return 0;
}

static int parse_route(struct rtmsg *rtm, struct route_list *list)
{
    struct ip_route route = {0};
    struct rtattr *attr;
    int attr_len;
    size_t addr_len;

    route.family = rtm->rtm_family;
    route.prefix_len = rtm->rtm_dst_len;
    route.table = rtm->rtm_table;
    route.route_type = rtm->rtm_type;
    route.scope = rtm->rtm_scope;
    route.protocol = rtm->rtm_protocol;

    if (route.family == AF_INET) {
        addr_len = 4;
        if (route.prefix_len > 32)
            return -EINVAL;
    } else if (route.family == AF_INET6) {
        addr_len = 16;
        if (route.prefix_len > 128)
            return -EINVAL;
    } else {
        return 0;
    }

    attr = RTM_RTA(rtm);
    attr_len = RTM_PAYLOAD((struct nlmsghdr *)
                           ((char *)rtm - NLMSG_HDRLEN));

    for (; RTA_OK(attr, attr_len); attr = RTA_NEXT(attr, attr_len)) {
        switch (attr->rta_type) {
        case RTA_DST:
            if (RTA_PAYLOAD(attr) < addr_len)
                return -EINVAL;

            memcpy(route.destination, RTA_DATA(attr), addr_len);
            break;

        case RTA_GATEWAY:
            if (RTA_PAYLOAD(attr) < addr_len)
                return -EINVAL;

            memcpy(route.gateway, RTA_DATA(attr), addr_len);
            route.has_gateway = true;
            break;

        case RTA_OIF:
            if (RTA_PAYLOAD(attr) < sizeof(route.ifindex))
                return -EINVAL;

            memcpy(&route.ifindex, RTA_DATA(attr),
                   sizeof(route.ifindex));
            break;

        case RTA_PRIORITY:
            if (RTA_PAYLOAD(attr) < sizeof(route.metric))
                return -EINVAL;

            memcpy(&route.metric, RTA_DATA(attr),
                   sizeof(route.metric));
            break;

        case RTA_TABLE:
            if (RTA_PAYLOAD(attr) < sizeof(route.table))
                return -EINVAL;

            memcpy(&route.table, RTA_DATA(attr),
                   sizeof(route.table));
            break;

        case RTA_MULTIPATH:
            /*
             * The current ip_route structure represents one gateway
             * and one interface. Do not misrepresent ECMP routes.
             */
            fprintf(stderr,
                    "RouteForge: multipath route not yet supported; "
                    "route skipped.\n");
            return 0;

        default:
            break;
        }
    }

    if (route.ifindex != 0) {
        if (!if_indextoname(route.ifindex, route.interface))
            snprintf(route.interface, sizeof(route.interface), "?");
    } else {
        snprintf(route.interface, sizeof(route.interface), "-");
    }

    return route_list_add(list, &route);
}

int route_discover(int family, struct route_list *list)
{
    struct {
        struct nlmsghdr nlh;
        struct rtmsg rtm;
    } req = {0};

    struct sockaddr_nl local = {
        .nl_family = AF_NETLINK
    };

    struct sockaddr_nl kernel = {
        .nl_family = AF_NETLINK
    };

    int fd;
    int ret = 0;

    if (!list || (family != AF_INET && family != AF_INET6))
        return -EINVAL;

    memset(list, 0, sizeof(*list));

    fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (fd < 0)
        return -errno;

    if (bind(fd, (struct sockaddr *)&local, sizeof(local)) < 0) {
        ret = -errno;
        goto out;
    }

    req.nlh.nlmsg_len = NLMSG_LENGTH(sizeof(struct rtmsg));
    req.nlh.nlmsg_type = RTM_GETROUTE;
    req.nlh.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    req.nlh.nlmsg_seq = NETLINK_SEQUENCE;
    req.rtm.rtm_family = family;

    if (sendto(fd, &req, req.nlh.nlmsg_len, 0,
               (struct sockaddr *)&kernel, sizeof(kernel)) < 0) {
        ret = -errno;
        goto out;
    }

    for (;;) {
        char buffer[NL_BUFFER_SIZE];
        struct sockaddr_nl sender = {0};
        struct iovec iov = {
            .iov_base = buffer,
            .iov_len = sizeof(buffer)
        };
        struct msghdr msg = {
            .msg_name = &sender,
            .msg_namelen = sizeof(sender),
            .msg_iov = &iov,
            .msg_iovlen = 1
        };

        ssize_t received = recvmsg(fd, &msg, 0);

        if (received < 0) {
            if (errno == EINTR)
                continue;

            ret = -errno;
            goto out;
        }

        if (received == 0) {
            ret = -EIO;
            goto out;
        }

        if (msg.msg_flags & MSG_TRUNC) {
            ret = -EMSGSIZE;
            goto out;
        }

        if (sender.nl_pid != 0)
            continue;

        int remaining = (int)received;
        struct nlmsghdr *nlh;

        for (nlh = (struct nlmsghdr *)buffer;
             NLMSG_OK(nlh, remaining);
             nlh = NLMSG_NEXT(nlh, remaining)) {

            if (nlh->nlmsg_seq != NETLINK_SEQUENCE)
                continue;

            if (nlh->nlmsg_flags & NLM_F_DUMP_INTR) {
                ret = -EINTR;
                goto out;
            }

            if (nlh->nlmsg_type == NLMSG_DONE)
                goto out;

            if (nlh->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *error = NLMSG_DATA(nlh);

                ret = error->error ? error->error : -EIO;
                goto out;
            }

            if (nlh->nlmsg_type != RTM_NEWROUTE)
                continue;

            if (nlh->nlmsg_len < NLMSG_LENGTH(sizeof(struct rtmsg))) {
                ret = -EINVAL;
                goto out;
            }

            struct rtmsg *rtm = NLMSG_DATA(nlh);

            if (rtm->rtm_family != family)
                continue;

            ret = parse_route(rtm, list);
            if (ret < 0)
                goto out;
        }

        if (remaining != 0) {
            ret = -EINVAL;
            goto out;
        }
    }

out:
    close(fd);

    if (ret < 0)
        route_list_free(list);

    return ret;
}

void route_list_free(struct route_list *list)
{
    if (!list)
        return;

    free(list->routes);
    memset(list, 0, sizeof(*list));
}