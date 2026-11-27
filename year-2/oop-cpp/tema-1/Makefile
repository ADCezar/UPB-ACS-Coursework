CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
TARGET = tema1

all: build

build:
	$(CXX) $(CXXFLAGS) -o $(TARGET) *.cpp

run: build
	./$(TARGET) samples/sample_input.txt output.txt

clean:
	rm -f $(TARGET) *.o output.txt

.PHONY: all build run clean
