# Makefile for Binary I/O Library

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -g
LDFLAGS = 

# Library source files
LIB_SOURCES = buffer_io.c endianness.c
LIB_OBJECTS = $(LIB_SOURCES:.c=.o)
LIB_HEADERS = buffer_io.h endianness.h

# Test files
TEST_SOURCE = test_binary_io.c
TEST_EXECUTABLE = test_binary_io

# Library name
LIBRARY = libbinaryio.a

.PHONY: all clean test

# Default target
all: $(LIBRARY) $(TEST_EXECUTABLE)

# Build static library
$(LIBRARY): $(LIB_OBJECTS)
	ar rcs $@ $^
	@echo "Library created: $@"

# Build test executable
$(TEST_EXECUTABLE): $(TEST_SOURCE) $(LIBRARY)
	$(CC) $(CFLAGS) -o $@ $< -L. -lbinaryio

# Generic rule for object files
%.o: %.c $(LIB_HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

# Run tests
test: $(TEST_EXECUTABLE)
	@echo "Running test suite..."
	@./$(TEST_EXECUTABLE)

# Clean build artifacts
clean:
	rm -f $(LIB_OBJECTS) $(LIBRARY) $(TEST_EXECUTABLE)
	rm -f test_read.bin test_write.bin
	@echo "Clean complete"

# Install library (optional)
install: $(LIBRARY)
	@echo "Installing library to /usr/local/lib..."
	@sudo cp $(LIBRARY) /usr/local/lib/
	@sudo cp $(LIB_HEADERS) /usr/local/include/
	@echo "Installation complete"
