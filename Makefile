# --- Wordle clone — Makefile ---

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDFLAGS  :=

SRC_DIR  := src
TEST_DIR := tests
OBJ_DIR  := build

# Reusable object files. Game.o is shared between the game and the tests.
GAME_OBJ     := $(OBJ_DIR)/Game.o
WORDLIST_OBJ := $(OBJ_DIR)/WordList.o
MAIN_OBJ     := $(OBJ_DIR)/main.o
TEST_OBJ     := $(OBJ_DIR)/test_judge.o

WORDLE_OBJS := $(GAME_OBJ) $(WORDLIST_OBJ) $(MAIN_OBJ)
TEST_OBJS   := $(GAME_OBJ) $(TEST_OBJ)

BIN      := wordle
TEST_BIN := test_judge

all: $(BIN)

$(BIN): $(WORDLE_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(TEST_BIN): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# .cpp -> .o for src/. The order-only `| $(OBJ_DIR)` ensures build/ exists.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# .cpp -> .o for tests/. Two pattern rules, both targeting build/%.o — make
# picks whichever has an existing prerequisite.
$(OBJ_DIR)/%.o: $(TEST_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: $(BIN)
	./$(BIN)

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf $(OBJ_DIR) $(BIN) $(TEST_BIN)

.PHONY: all run test clean
