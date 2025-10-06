# Makefile for Storage Manager Assignment

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Werror -g -I.

# Source files
SOURCES = storage_mgr.c dberror.c test_assign1_1.c
OBJECTS = $(SOURCES:.c=.o)

# Executable name
TARGET = test_assign1

# Default target
all: $(TARGET)

# Rule to link the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

# Rule to compile C source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build files
clean:
	rm -f $(TARGET) $(OBJECTS)

# Phony targets
.PHONY: all clean