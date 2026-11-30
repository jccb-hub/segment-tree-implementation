CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -O0

all: test bench

test: main.cpp segmentTree.cpp segmentTree.h commonTests.h
	$(CXX) $(CXXFLAGS) main.cpp segmentTree.cpp -o test

bench: bench.cpp segmentTree.cpp segmentTree.h
	$(CXX) $(CXXFLAGS) bench.cpp segmentTree.cpp -o bench

clean:
	rm -f test bench
