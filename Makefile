CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O2
VERSION := $(shell cat VERSION)
CPPFLAGS := -D_DEFAULT_SOURCE -Iinclude -DROUTEFORGE_VERSION='"$(VERSION)"'
DEBUG ?= 0

# Enable diagnostic logging and debug-friendly compiler output across all sources.
ifeq ($(DEBUG),1)
CPPFLAGS += -DROUTEFORGE_DEBUG
CFLAGS := $(filter-out -O%,$(CFLAGS)) -O0 -g3
endif

# Project inputs and output binary.
TARGET := routeforge
SRC := src/*.c
HEADERS := include/*.h

.PHONY: all clean debug test help

# Default build.
all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS) VERSION
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SRC)

# Clean build with ROUTEFORGE_DEBUG enabled in every source file.
debug:
	$(MAKE) clean
	$(MAKE) DEBUG=1 all

# Remove the generated binary.
clean:
	rm -f $(TARGET)

# Run command-line smoke tests.
test: $(TARGET)
	@./$(TARGET) --help >/dev/null
	@./$(TARGET) --version | grep -Fx "RouteForge $(VERSION)" >/dev/null
	@./$(TARGET) -4 >/dev/null
	@./$(TARGET) >/dev/null
	@./$(TARGET) -6 | grep -q "future work"
	@echo "All tests passed"

# Show available build and test targets.
help:
	@echo "Targets:"
	@echo "  make          Build routeforge"
	@echo "  make debug    Clean build with debug logging enabled"
	@echo "  make test     Run CLI smoke tests"
	@echo "  make clean    Remove the binary"
	@echo "  make help     Show this help"
