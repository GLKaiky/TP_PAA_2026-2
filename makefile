CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude

COMMON_SRCS = src/backtracking.cpp src/branch_and_bound.cpp
COMMON_OBJS = $(COMMON_SRCS:.cpp=.o)

all: knapsack benchmark

knapsack: src/main.o $(COMMON_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

benchmark: src/benchmark.o $(COMMON_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o knapsack benchmark