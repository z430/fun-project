# Compiler
CC = gcc

# Compiler flags
# -Wall: Enable all standard warnings
# -Wextra: Enable extra warnings
# -std=c11: Use C11 standard
# -g: Include debug information
# -O2: Optimization level 2
CFLAGS = -Wall -Wextra -std=c11 -g -O2

# Executable name
TARGET = model_mem_metrics

# Source files
SRCS = main.c

# Object files (automatically generated)
OBJS = $(SRCS:.c=.o)

# Default target: build the executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target: remove compiled files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean