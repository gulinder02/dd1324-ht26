# Use the C compiler selected by make, defaulting to cc.
CC ?= cc
# Set warning and optimization flags unless the caller overrides them.
CFLAGS ?= -Wall -Wextra -O2
# Place the generated executables in the bin directory.
BIN_DIR := bin

# These names are build actions, not files that should be created.
.PHONY: all clean target zipper viewer

# Build both programs by default.
all: zipper viewer
# Keep target as an alias for building both programs.
target: zipper viewer

# Build the zipper executable.
zipper: $(BIN_DIR)/zipper
# Build the viewer executable.
viewer: $(BIN_DIR)/viewer

# Create the output directory before compiling.
$(BIN_DIR):
	mkdir -p $@

# Compile the zipper program into the output directory.
$(BIN_DIR)/zipper: zipper.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

# Compile the viewer program into the output directory.
$(BIN_DIR)/viewer: viewer.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

# Remove the generated executables.
clean:
	rm -f $(BIN_DIR)/zipper $(BIN_DIR)/viewer
