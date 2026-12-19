CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
CPPFLAGS ?= -Isrc
BUILD_DIR := build

ENGINE_SOURCES := src/main.c src/engine.c
TEST_SOURCES := tests/test_engine.c src/engine.c

.PHONY: all test clean

all: $(BUILD_DIR)/engine

$(BUILD_DIR)/engine: $(ENGINE_SOURCES) src/engine.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(ENGINE_SOURCES) -o $@

$(BUILD_DIR)/test_engine: $(TEST_SOURCES) src/engine.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SOURCES) -o $@

test: $(BUILD_DIR)/test_engine
	./$(BUILD_DIR)/test_engine

clean:
	rm -rf $(BUILD_DIR)
