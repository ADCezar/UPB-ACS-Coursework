CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = arena
SOURCES = $(wildcard *.cpp)
OBJS = $(SOURCES:.cpp=.o)

all: build

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: build
	./$(TARGET) < samples/sample_input.txt > output.txt

clean:
	rm -f *.o $(TARGET) output.txt

.PHONY: all build run clean
