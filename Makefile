CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -O0

all: test

test: main.cpp segmentTree.cpp segmentTree.h commonTests.h
	$(CXX) $(CXXFLAGS) main.cpp segmentTree.cpp -o test

clean:
	rm -f test
