CC = g++

SDL2_INCLUDE_PATHS ?= $(shell pkg-config --cflags sdl2 SDL2_image SDL2_ttf SDL2_mixer 2>/dev/null)
COMPILER_FLAGS := -std=c++20 -g -O0 -Wall -Wextra -Iinclude $(SDL2_INCLUDE_PATHS)

LINKER_FLAGS := -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

BUILD_DIR := build

LIB_SRC := $(wildcard src/*.cpp)
LIB_OBJS := $(patsubst src/%.cpp, $(BUILD_DIR)/lib/%.o, $(LIB_SRC))
LIB_TARGET := $(BUILD_DIR)/graphic_layer.a

TEST_SRC := $(wildcard tests/*.cpp)
TEST_OBJS := $(patsubst tests/%.cpp, $(BUILD_DIR)/tests/%.o, $(TEST_SRC))
TEST_TARGET := $(BUILD_DIR)/main

.PHONY: lib test clean

lib: $(LIB_TARGET)

$(LIB_TARGET): $(LIB_OBJS)
	mkdir -p $(dir $@)
	ar rcs $@ $^

$(BUILD_DIR)/lib/%.o: src/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(COMPILER_FLAGS) -c $< -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)


$(TEST_TARGET): $(TEST_OBJS) $(LIB_TARGET)
	mkdir -p $(dir $@)
	$(CC) $(TEST_OBJS) $(LIB_TARGET) -o $@ $(LINKER_FLAGS)

$(BUILD_DIR)/tests/%.o: tests/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(COMPILER_FLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)