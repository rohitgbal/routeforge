
# CIDR Optimization

## Overview

CIDR optimization identifies opportunities to simplify
Linux routing tables by aggregating compatible network routes.

RouteForge aims to provide safe optimization recommendations
without automatically modifying kernel routing tables.

## What is CIDR aggregation?

CIDR aggregation combines multiple contiguous IP networks
into a larger network prefix when their address ranges
and routing attributes are compatible.

Example:

| Network | Prefix |
|---|---|
| 192.168.0.0 | /24 |
| 192.168.1.0 | /24 |
| 192.168.2.0 | /24 |
| 192.168.3.0 | /24 |

These four networks can be represented as:

`192.168.0.0/23`

## Planned RouteForge functionality

- Identify contiguous networks.
- Check compatible gateways and interfaces.
- Compare route metrics and routing tables.
- Detect aggregation opportunities.
- Generate optimization recommendations.

## Safety

RouteForge will initially operate in read-only mode.

It will display recommendations without changing
the Linux kernel routing table.
