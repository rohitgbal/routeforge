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

int route_discover(int family, struct route_list *list)
{
    struct {
        struct nlmsghdr nlh;
        struct rtmsg rtm;
    } req;

    struct sockaddr_nl addr = {
        .nl_family = AF_NETLINK
    };

    char buffer[NL_BUFFER_SIZE];

    struct nlmsghdr *nlh;
    struct rtmsg *rtm;

    struct sockaddr_nl kernel = {
        .nl_family = AF_NETLINK
    };

    int fd;
    int len;

    if (!list || (family != AF_INET && family != AF_INET6))
        return -EINVAL;

    memset(list, 0, sizeof(*list));
    memset(&req, 0, sizeof(req));

    fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (fd < 0)
        return -errno;

    req.nlh.nlmsg_len = NLMSG_LENGTH(sizeof(struct rtmsg));
    req.nlh.nlmsg_type = RTM_GETROUTE;
    req.nlh.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    req.nlh.nlmsg_seq = 1;

    req.rtm.rtm_family = family;

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        int err = -errno;
        close(fd);
        return err;
    }

    if (sendto(fd, &req, req.nlh.nlmsg_len, 0,
               (struct sockaddr *)&kernel, sizeof(kernel)) < 0) {
        int err = -errno;
        close(fd);
        return err;
    }

    for (;;) {
        len = recv(fd, buffer, sizeof(buffer), 0);

        if (len < 0) {
            if (errno == EINTR)
                continue;

            int err = -errno;
            close(fd);
            return err;
        }

        if (len == 0)
            break;

        for (nlh = (struct nlmsghdr *)buffer;
             NLMSG_OK(nlh, len);
             nlh = NLMSG_NEXT(nlh, len)) {

            if (nlh->nlmsg_type == NLMSG_DONE)
                goto done;

            if (nlh->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *e = NLMSG_DATA(nlh);
                int err = e->error ? e->error : -EIO;
                close(fd);
                return err;
            }

            if (nlh->nlmsg_type != RTM_NEWROUTE)
                continue;

            rtm = NLMSG_DATA(nlh);

            if (rtm->rtm_family != family)
                continue;

            /*
             * Route attribute extraction and storage
             * will be implemented in the next section.
             */
        }
    }

done:
    close(fd);
    return 0;
}

void route_list_free(struct route_list *list)
{
    if (!list)
        return;

    free(list->routes);
    memset(list, 0, sizeof(*list));
}
