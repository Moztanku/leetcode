BIN_DIR = bin

CXX = clang++
CXXFLAGS = -std=c++23 -O3 -Iinclude

PROBLEMS = $(wildcard problems/*.cpp)
BINARIES = $(patsubst problems/%.cpp, $(BIN_DIR)/%, $(PROBLEMS))

.PHONY: all clean

all: $(BINARIES)

$(BIN_DIR):
	$(info Creating directory: $@)
	@mkdir -p $@

$(BIN_DIR)/%: problems/%.cpp include/*.hpp | $(BIN_DIR)
	$(info Building: $@)
	@$(CXX) $(CXXFLAGS) $< -o $@
