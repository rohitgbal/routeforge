CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O2
VERSION := $(shell cat VERSION)
CPPFLAGS := -D_DEFAULT_SOURCE -Iinclude -DROUTEFORGE_VERSION='"$(VERSION)"'

TARGET := routeforge
SRC := src/*.c
HEADERS := include/*.h

.PHONY: all clean test help

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS) VERSION
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)

test: $(TARGET)
	@./$(TARGET) --help >/dev/null
	@./$(TARGET) --version | grep -Fx "RouteForge $(VERSION)" >/dev/null
	@./$(TARGET) -4 >/dev/null
	@./$(TARGET) >/dev/null
	@./$(TARGET) -6 | grep -q "future work"
	@echo "All tests passed"

help:
	@echo "Targets:"
	@echo "  make          Build routeforge"
	@echo "  make test     Run CLI smoke tests"
	@echo "  make clean    Remove the binary"
	@echo "  make help     Show Makefile targets"
