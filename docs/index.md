# RouteForge

**An open-source Linux routing table analyzer and CIDR optimization toolkit written in C.**

RouteForge is a Linux networking utility designed to help system administrators inspect, analyze and optimize IP routing tables.

It provides route discovery, routing-table analysis and CIDR optimization recommendations through a simple command-line interface.

## Features

- IPv4 route discovery.
- Routing table visualization.
- Duplicate route detection.
- Overlapping network identification.
- CIDR optimization recommendations.
- Lightweight implementation in C.
- Linux kernel routing information integration.

## Project Goals

RouteForge aims to simplify routing-table management by helping administrators understand existing routes and identify potential optimization opportunities.

We handle route analysis and optimization recommendations, so system administrators can focus on what matters most.

## Architecture

RouteForge is organized into independent modules:

- **Route Discovery:** Retrieves routing information from the Linux kernel.
- **Route Display:** Presents routes in a readable format.
- **Route Analysis:** Identifies duplicate and overlapping routes.
- **CIDR Optimizer:** Recommends possible network aggregation.

## Safety

RouteForge initially operates in read-only mode. It analyzes existing routes and provides recommendations without automatically modifying the Linux kernel routing table.

## Requirements

- Linux operating system.
- GCC or compatible C compiler.
- GNU Make.
- Linux development headers.

## License

RouteForge is open-source software. See the LICENSE file for licensing information.