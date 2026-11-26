# RouteForge

**Less time on routes. More time for everything else.**

RouteForge is an open-source Linux routing-table analyzer and CIDR optimization toolkit written in C.

The initial project skeleton is intentionally read-only. Its first milestone is to discover and display the routes currently installed in the Linux kernel. Analysis and optimization recommendations will be added after route discovery is reliable.

## Current status

- [x] Initial C project structure
- [x] Shared route data model
- [x] Build system and basic test target
- [ ] IPv4 route discovery through Netlink
- [ ] IPv6 route discovery through Netlink
- [ ] Route display (CIDR, gateway, interface, metric, table)
- [ ] Duplicate and overlap analysis
- [ ] Safe CIDR aggregation recommendations

## Build

```sh
make
```

## Run tests

```sh
make test
```

## Run

```sh
./routeforge
```

Route discovery is not implemented yet, so the executable currently reports `Function not implemented`. The next milestone is implementing a Netlink `RTM_GETROUTE` dump.

## License

License selection is still to be finalized. Add the chosen full license text to `LICENSE` before publishing the repository.
