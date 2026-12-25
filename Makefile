CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2 -g
LDFLAGS  ?=
BUILD    := build

SRCS := $(wildcard src/*.c)
BINS := $(patsubst src/%.c,$(BUILD)/%,$(SRCS))

.PHONY: all clean run-% format

all: $(BINS)

# Each src/<name>.c builds into its own program: build/<name>
$(BUILD)/%: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

$(BUILD):
	mkdir -p $(BUILD)

# Usage: make run-hello
run-%: $(BUILD)/%
	./$<

format:
	clang-format -i $(wildcard src/*.c src/*.h)

clean:
	rm -rf $(BUILD)
