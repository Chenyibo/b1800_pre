# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build

# Target executable
TARGET = function_optimizer

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/expression.c
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/expression.o

# Build rules
all: $(TARGET)

$(TARGET): $(OBJS)
    $(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
    mkdir -p $(BUILD_DIR)
    $(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Clean up build files
clean:
    rm -rf $(BUILD_DIR) $(TARGET)

# Run the program
run: all
    ./$(TARGET)