# Makefile for Shortest Path Algorithm Performance Testing
# Compiles all heap implementations and testing framework

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
INCLUDES = -Iinclude
LIBS = -lm

# Directories
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Create directories if they don't exist
$(shell mkdir -p $(OBJ_DIR) $(BIN_DIR))

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/graph.c \
          $(SRC_DIR)/test_harness.c \
          $(SRC_DIR)/benchmark.c \
          $(SRC_DIR)/comparison.c \
          $(SRC_DIR)/dijkstra.c \
          $(SRC_DIR)/binary_heap.c \
          $(SRC_DIR)/pairing_heap.c \
          $(SRC_DIR)/fib_heap.c

# Object files
OBJECTS = $(SOURCES:%.c=$(OBJ_DIR)/%.o)

# Target executable
TARGET = $(BIN_DIR)/shortest_path_test

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJECTS)
	@echo "Linking executable..."
	$(CC) $(OBJECTS) -o $@ $(LIBS)
	@echo "Build complete: $@"

# Compile source files
$(OBJ_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean build files
clean:
	@echo "Cleaning build files..."
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Create results directory
results_dir:
	mkdir -p results

# Run tests with sample data
test: $(TARGET) results_dir
	@echo "Running basic tests..."
	./$(TARGET) -c
	@echo "Running performance test with sample graph..."
	./$(TARGET) -q 100 -r 3 -v

# Run benchmark suite
benchmark: $(TARGET) results_dir
	@echo "Running full benchmark suite..."
	./$(TARGET) -b -r 5

# Debug build
debug: CFLAGS += -DDEBUG -g3 -O0
debug: $(TARGET)

# Release build
release: CFLAGS += -DNDEBUG -O3
release: clean $(TARGET)

# Check for memory leaks (requires valgrind)
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) -q 50 -r 1

# Install (copy to system directory - adjust as needed)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/shortest_path_test

# Display help
help:
	@echo "Shortest Path Algorithm Testing - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all       - Build the main executable (default)"
	@echo "  clean     - Remove all build files"
	@echo "  test      - Run basic correctness and performance tests"
	@echo "  benchmark - Run full benchmark suite"
	@echo "  debug     - Build with debug symbols and no optimization"
	@echo "  release   - Build optimized release version"
	@echo "  memcheck  - Run with valgrind memory checker"
	@echo "  install   - Install to system directory"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Usage Examples:"
	@echo "  make              # Build the project"
	@echo "  make test         # Run basic tests"
	@echo "  make benchmark    # Run comprehensive benchmarks"
	@echo "  make clean all    # Clean rebuild"
	@echo ""
	@echo "Manual Execution:"
	@echo "  ./bin/shortest_path_test -h    # Show program help"
	@echo "  ./bin/shortest_path_test -c    # Run correctness tests"
	@echo "  ./bin/shortest_path_test -q 1000 -r 5  # Performance test"

# Show compilation status
status:
	@echo "=== Build Configuration ==="
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Includes: $(INCLUDES)"
	@echo "Libraries: $(LIBS)"
	@echo "Sources: $(words $(SOURCES)) files"
	@echo "Target: $(TARGET)"
	@echo "=========================="

# Dependencies (simplified - in a full project you'd use automatic dependency generation)
$(OBJ_DIR)/$(SRC_DIR)/main.o: $(SRC_DIR)/main.c $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/test_harness.h $(INCLUDE_DIR)/comparison.h $(INCLUDE_DIR)/benchmark.h
$(OBJ_DIR)/$(SRC_DIR)/graph.o: $(SRC_DIR)/graph.c $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/dijkstra.h
$(OBJ_DIR)/$(SRC_DIR)/test_harness.o: $(SRC_DIR)/test_harness.c $(INCLUDE_DIR)/test_harness.h $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/dijkstra.h
$(OBJ_DIR)/$(SRC_DIR)/benchmark.o: $(SRC_DIR)/benchmark.c $(INCLUDE_DIR)/benchmark.h $(INCLUDE_DIR)/test_harness.h
$(OBJ_DIR)/$(SRC_DIR)/comparison.o: $(SRC_DIR)/comparison.c $(INCLUDE_DIR)/comparison.h $(INCLUDE_DIR)/test_harness.h
$(OBJ_DIR)/$(SRC_DIR)/dijkstra.o: $(SRC_DIR)/dijkstra.c $(INCLUDE_DIR)/dijkstra.h $(INCLUDE_DIR)/fib_heap.h
$(OBJ_DIR)/$(SRC_DIR)/binary_heap.o: $(SRC_DIR)/binary_heap.c $(INCLUDE_DIR)/binary_heap.h $(INCLUDE_DIR)/heap_interface.h
$(OBJ_DIR)/$(SRC_DIR)/pairing_heap.o: $(SRC_DIR)/pairing_heap.c $(INCLUDE_DIR)/pairing_heap.h $(INCLUDE_DIR)/heap_interface.h
$(OBJ_DIR)/$(SRC_DIR)/fib_heap.o: $(SRC_DIR)/fib_heap.c $(INCLUDE_DIR)/fib_heap.h

.PHONY: all clean test benchmark debug release memcheck install help status results_dir