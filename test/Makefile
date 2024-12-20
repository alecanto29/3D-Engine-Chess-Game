CXX = g++
CXXFLAGS = -Wall -g -std=c++11

BIN_DIR = bin
OBJ_DIR = obj

TARGET = $(BIN_DIR)/test_runner
SRC = test.cpp
OBJ = $(OBJ_DIR)/test.o

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

$(OBJ): $(SRC)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(SRC) -o $(OBJ)

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)

run_tests: all
	./$(TARGET)