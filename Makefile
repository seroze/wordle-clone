# --- Wordle clone — Makefile ---

# Compiler and flags
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
LDFLAGS  :=

# Directories
SRC_DIR := src
OBJ_DIR := build
BIN     := wordle

# Find every .cpp under src/ and compute matching .o under build/
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# Default target — what `make` builds with no arguments
all: $(BIN)

# Link step: turn the object files into a final executable
$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS)

# Compile step: each .cpp becomes a .o
# `| $(OBJ_DIR)` is an "order-only" prerequisite — make sure the dir exists,
# but don't rebuild objects just because the dir's mtime changed.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -rf $(OBJ_DIR) $(BIN)

.PHONY: all run clean
