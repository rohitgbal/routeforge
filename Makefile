CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O2

TARGET := routeforge
SRC := src/main.c

.PHONY: all clean test help

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

test:
	@$(MAKE) --no-print-directory clean
	@$(MAKE) --no-print-directory $(TARGET)
	@./$(TARGET) --help >/dev/null
	@./$(TARGET) -4 >/dev/null
	@./$(TARGET) -6 >/dev/null
	@./$(TARGET) -a >/dev/null
	@echo "All tests passed"

help:
	@echo "Targets:"
	@echo "  make          Build routeforge"
	@echo "  make test     Build and run CLI smoke tests"
	@echo "  make clean    Remove the binary"
	@echo "  make help     Show Makefile targets"
