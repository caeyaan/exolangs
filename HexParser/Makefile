CC ?= cc
CFLAGS ?= -std=c23 -Wall -Wextra -Wno-unused-parameter
SRC := HexParser.c
BIN := HexParser

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) | build
	$(CC) $(CFLAGS) -o $@ $(SRC)

build:
	mkdir -p build

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build
