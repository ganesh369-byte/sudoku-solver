CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra
SRC = src/sudoku_solver.cpp
TARGET = sudoku_solver

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
