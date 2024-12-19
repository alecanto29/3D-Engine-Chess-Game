# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -g -std=c++11

# Directories
BIN_DIR = bin
OBJ_DIR = obj

# Files
TARGET = $(BIN_DIR)/test_runner
SRC = test.cpp
OBJ = $(OBJ_DIR)/test.o

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compile test.cpp to test.o
$(OBJ): $(SRC)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(SRC) -o $(OBJ)

# Clean up build files
clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)

# Run tests
run_tests: all
	./$(TARGET)