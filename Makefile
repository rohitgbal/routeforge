CC = gcc
INSTALL = install

TARGET = routeforge
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin

VERSION_HEADER = include/routeforge.h
VERSION_SCRIPT = scripts/bump-version.sh

CFLAGS = -Iinclude -O2 -g -std=c11 \
         -Wall -Wextra -Wpedantic
SRC = src/main.c \
      src/route_discovery.c \
      src/route_list.c \
      src/route_filter.c \
      src/route_display.c

OBJ = $(SRC:.c=.o)

TEST_TARGET = tests/test_routes
TEST_SRC = tests/test_routes.c src/route_list.c src/route_filter.c

.PHONY: all clean test install uninstall bump-version

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_TARGET): $(TEST_SRC)
	$(CC) $(CFLAGS) -o $@ $(TEST_SRC)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

bump-version:
	./$(VERSION_SCRIPT)

install: $(TARGET)
	$(INSTALL) -d $(DESTDIR)$(BINDIR)
	$(INSTALL) -m 0755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_TARGET)
