CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS := -Iinclude

TARGET := routeforge.out
SRC := src/main.c src/get4.c src/route4.c src/display4.c
HEADERS := include/get4.h include/route4.h include/display4.h

.PHONY: all clean test help

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)

test: $(TARGET)
	@./$(TARGET) --help >/dev/null
	@./$(TARGET) -4 >/dev/null
	@./$(TARGET) >/dev/null
	@./$(TARGET) -6 | grep -q "future work"
	@echo "All tests passed"

help:
	@Targets:
	@echo "  make          Build routeforge"
	@echo "  make test     Run CLI smoke tests"
	@echo "  make clean    Remove the binary"
	@echo "  make help     Show Makefile targets"
