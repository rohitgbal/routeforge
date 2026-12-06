# RouteForge

RouteForge reads the Linux kernel IPv4 routing table from `/proc/net/route`.

## Build

```sh
make
```

## Usage

```text
./routeforge        # Show IPv4 routes (default)
./routeforge -4     # Show IPv4 routes
./routeforge -h     # Show help
./routeforge -6     # IPv6 support is future work
./routeforge -a     # IPv6 support is future work
```

## Test

```sh
make test
```

## Future Work

IPv6 route-table support (`-6` and `-a`) is not implemented yet.
