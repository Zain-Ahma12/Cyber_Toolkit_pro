# Makefile (MSYS2 / MinGW / Git Bash)
CC := gcc
CFLAGS := -Wall -Wextra -O2 -I./src

SRC_DIR := ./src
BUILD_DIR := ./build
TARGET := $(BUILD_DIR)/cyber_toolkit.exe

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run dirs

all: $(TARGET)

# Ensure build dir exists
dirs:
	mkdir -p $(BUILD_DIR)

# Compile each .c to .o in build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | dirs
	$(CC) $(CFLAGS) -c $< -o $@

# Link
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Run the exe from the build directory
run: $(TARGET)
	@echo "Running $(TARGET) ..."
	cd $(BUILD_DIR) && ./cyber_toolkit.exe

clean:
	rm -f $(BUILD_DIR)/*.o $(TARGET)

