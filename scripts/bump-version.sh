#!/bin/sh

set -eu

HEADER="include/routeforge.h"

if [ ! -f "$HEADER" ]; then
    echo "ERROR: $HEADER not found"
    exit 1
fi

major=$(awk '$2 == "ROUTEFORGE_VERSION_MAJOR" {print $3}' "$HEADER")
minor=$(awk '$2 == "ROUTEFORGE_VERSION_MINOR" {print $3}' "$HEADER")
patch=$(awk '$2 == "ROUTEFORGE_VERSION_PATCH" {print $3}' "$HEADER")

if [ -z "$major" ] || [ -z "$minor" ] || [ -z "$patch" ]; then
    echo "ERROR: Could not read version definitions"
    exit 1
fi

patch=$((patch + 1))

version="${major}.${minor}.${patch}"

tmp=$(mktemp "${HEADER}.XXXXXX")

cleanup()
{
    rm -f "$tmp"
}

trap cleanup EXIT HUP INT TERM

awk -v patch="$patch" -v version="$version" '
$2 == "ROUTEFORGE_VERSION_PATCH" {
    print "#define ROUTEFORGE_VERSION_PATCH " patch
    next
}

$2 == "ROUTEFORGE_VERSION" {
    print "#define ROUTEFORGE_VERSION \"" version "\""
    next
}

{
    print
}
' "$HEADER" > "$tmp"

mv "$tmp" "$HEADER"

echo "RouteForge version updated: $version"