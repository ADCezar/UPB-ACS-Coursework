CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
TARGET = ferma
SOURCES = $(wildcard *.cpp)
OBJS = $(SOURCES:.cpp=.o)

all: build

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: build
	./$(TARGET) samples/sample_small.txt output.txt

clean:
	rm -f *.o $(TARGET) output.txt

.PHONY: all build run clean
