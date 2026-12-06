CXX = g++
CXXFLAGS = -std=c++26 -O2 -Wall -Wextra -fmax-errors=1 -fconcepts-diagnostics-depth=1

SRC = main.cpp
TARGET = bin/main

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) < input/input.txt

test: $(TARGET)
	./$(TARGET) < input/example.txt

clean:
	rm -rf bin/*
