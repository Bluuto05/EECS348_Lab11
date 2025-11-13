CXX     = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET  = matrix_ops
SRC     = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)
