CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
CPPFLAGS ?= -Isrc
BUILD_DIR := build

ENGINE_SOURCES := src/main.c src/engine.c src/sequence_io.c src/project.c src/compositing.c
TEST_SOURCES := tests/test_engine.c src/engine.c
IO_TEST_SOURCES := tests/test_sequence_io.c src/engine.c src/sequence_io.c
PROJECT_TEST_SOURCES := tests/test_project.c src/engine.c src/project.c
COMPOSITING_TEST_SOURCES := tests/test_compositing.c src/engine.c src/compositing.c
BENCHMARK_SOURCES := tests/benchmark_engine.c src/engine.c

.PHONY: all test benchmark clean

all: $(BUILD_DIR)/engine

$(BUILD_DIR)/engine: $(ENGINE_SOURCES) src/engine.h src/sequence_io.h src/project.h src/compositing.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(ENGINE_SOURCES) -o $@

$(BUILD_DIR)/test_engine: $(TEST_SOURCES) src/engine.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SOURCES) -o $@

$(BUILD_DIR)/test_sequence_io: $(IO_TEST_SOURCES) src/engine.h src/sequence_io.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(IO_TEST_SOURCES) -o $@

$(BUILD_DIR)/test_project: $(PROJECT_TEST_SOURCES) src/engine.h src/project.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(PROJECT_TEST_SOURCES) -o $@

$(BUILD_DIR)/test_compositing: $(COMPOSITING_TEST_SOURCES) src/engine.h src/compositing.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(COMPOSITING_TEST_SOURCES) -o $@

$(BUILD_DIR)/benchmark_engine: $(BENCHMARK_SOURCES) src/engine.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(BENCHMARK_SOURCES) -o $@

test: $(BUILD_DIR)/test_engine $(BUILD_DIR)/test_sequence_io $(BUILD_DIR)/test_project $(BUILD_DIR)/test_compositing
	./$(BUILD_DIR)/test_engine
	./$(BUILD_DIR)/test_sequence_io
	./$(BUILD_DIR)/test_project
	./$(BUILD_DIR)/test_compositing

benchmark: $(BUILD_DIR)/benchmark_engine
	./$(BUILD_DIR)/benchmark_engine

clean:
	rm -rf $(BUILD_DIR)
