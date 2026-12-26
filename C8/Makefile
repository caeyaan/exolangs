CC ?= cc
CFLAGS ?= -std=c23 -Wall -Wextra -Wno-unused-parameter
SRC := $(wildcard src/*.c)
BIN := build/c8

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) | build
	clear
	$(CC) $(CFLAGS) -o $@ $(SRC)

build:
	mkdir -p build

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build
