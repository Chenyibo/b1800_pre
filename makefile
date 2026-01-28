# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
TEST_DIR = tests

# Target executable
TARGET = function_optimizer
TEST_TARGET = test_expressions

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/expression.c
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/expression.o

# Test source files
TEST_SRCS = $(TEST_DIR)/test_expressions.c $(SRC_DIR)/expression.c
TEST_OBJS = $(BUILD_DIR)/test_expressions.o $(BUILD_DIR)/test_expression.o

# Build rules
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Test rules
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(BUILD_DIR)/test_expressions.o $(BUILD_DIR)/expression_test.o
	$(CC) $(CFLAGS) -o $(TEST_TARGET) $(BUILD_DIR)/test_expressions.o $(BUILD_DIR)/expression_test.o

$(BUILD_DIR)/test_expressions.o: $(TEST_DIR)/test_expressions.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $(TEST_DIR)/test_expressions.c -o $(BUILD_DIR)/test_expressions.o

$(BUILD_DIR)/expression_test.o: $(SRC_DIR)/expression.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $(SRC_DIR)/expression.c -o $(BUILD_DIR)/expression_test.o

# Clean up build files
clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TEST_TARGET)

# Run the program
run: all
	./$(TARGET)