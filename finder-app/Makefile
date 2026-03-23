# Compiler settings
CC ?= gcc
CFLAGS = -Wall -Wextra -O2

# Source and target
SRC = writer.c
OBJ = $(SRC:.c=.o)
TARGET = writer

# Use CROSS_COMPILE if defined
ifdef CROSS_COMPILE
CC := $(CROSS_COMPILE)gcc
endif

# Default target
all: $(TARGET)

# Build the target
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target
clean:
	rm -f $(OBJ) $(TARGET)
