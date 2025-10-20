CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -I ../include/ -I/opt/homebrew/include -O3

TARGET = sudoku
OBJS = main.o grid.o lib.o checker.o solver.o grid_hex.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: ../%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@