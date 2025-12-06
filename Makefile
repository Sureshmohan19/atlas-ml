# +---------------------------------------------------------------------------+
# |  atlas - Developer Build System                                           |
# +---------------------------------------------------------------------------+

CC = gcc
CFLAGS = -Wall -Wextra -O2 -Itui -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lncursesw -lcjson -lm

# Directories
SRC_DIR = tui
OBJ_DIR = build
BIN_DIR = bin

# Output Binary Name
TARGET = $(BIN_DIR)/atlas

# Find all C files in tui/
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Convert .c files to .o files in build/
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean run check copy-to-python

# Default target: Compile the binary
all: $(TARGET)

# Link: Create the executable
$(TARGET): $(OBJS) | $(BIN_DIR)
	@echo "Linking $(TARGET)..."
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compile: Create object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Create directories if they don't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# --- UTILITIES ---

# Run the C binary directly (skip Python)
run: all
	@echo "--- Running Local C Binary ---"
	./$(TARGET) run

# Copy the compiled binary into the Python source tree
# (Useful if you want to run 'python3 -m atlas_ml.main' locally)
copy-to-python: all
	@echo "Copying binary to src/atlas_ml/..."
	cp $(TARGET) src/atlas_ml/atlas_tui
	@echo "Done."

# Clean up everything
clean:
	@echo "Cleaning project..."
	rm -rf $(OBJ_DIR) $(BIN_DIR) dist build *.egg-info
	rm -f src/atlas_ml/atlas_tui
	find . -name "__pycache__" -type d -exec rm -rf {} +
	@echo "Cleaned."

# Dependency Check
check:
	@pkg-config --exists ncursesw || (echo "Error: ncursesw missing"; exit 1)
	@pkg-config --exists libcjson || (echo "Error: libcjson missing"; exit 1)
	@echo "Dependencies OK."