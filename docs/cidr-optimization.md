<<<<<<< HEAD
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
=======

>>>>>>> b0d83cb56a54e8f3c2ef5abc5f6c3d49b8847c69
