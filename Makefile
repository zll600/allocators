CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11
DEBUG_FLAGS = -g -O0 -DDEBUG
RELEASE_FLAGS = -O3 -DNDEBUG
SANITIZE_FLAGS = -fsanitize=address -fsanitize=undefined

TARGET = memory_demo
SOURCE = memory_allocation_demo.c

.PHONY: all clean run debug release sanitize help

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -o $(TARGET) $(SOURCE)
	@echo "Built $(TARGET) with debug flags"

debug: $(SOURCE)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -o $(TARGET)_debug $(SOURCE)
	@echo "Built $(TARGET)_debug with debug symbols"

release: $(SOURCE)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -o $(TARGET)_release $(SOURCE)
	@echo "Built $(TARGET)_release with optimizations"

sanitize: $(SOURCE)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(SANITIZE_FLAGS) -o $(TARGET)_sanitize $(SOURCE)
	@echo "Built $(TARGET)_sanitize with address sanitizer"

run: $(TARGET)
	@echo "Running memory allocation demonstration..."
	@echo ""
	@./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET)_debug $(TARGET)_release $(TARGET)_sanitize
	@echo "Cleaned all build artifacts"

help:
	@echo "Memory Allocation Demo - Makefile targets:"
	@echo ""
	@echo "  make          - Build with debug flags (default)"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make release  - Build with optimizations"
	@echo "  make sanitize - Build with address sanitizer"
	@echo "  make run      - Build and run the demonstration"
	@echo "  make clean    - Remove all built executables"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make run                 # Build and run the demo"
	@echo "  make release && ./memory_demo_release  # Optimized build"
	@echo "  make sanitize && ./memory_demo_sanitize # Check for memory errors"