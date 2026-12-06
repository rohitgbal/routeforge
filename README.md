# RouteForge

RouteForge displays IPv4 routes from the Linux kernel using rtnetlink.

## Version

The project version is stored in `VERSION` and injected into the built executable.

```sh
make
./routeforge --version
```

To update the version, edit `VERSION` using `MAJOR.MINOR.PATCH` format, then rebuild with `make clean && make`.

## Build

```sh
make
```

## Usage

```text
./routeforge        # Show IPv4 routes (default)
./routeforge -4     # Show IPv4 routes
./routeforge -h     # Show help
./routeforge -V     # Show version
./routeforge -6     # IPv6 support is future work
./routeforge -a     # IPv6 support is future work
```

## Test

```sh
make test
```

## Future Work

IPv6 route-table support (`-6` and `-a`) is not implemented yet.
