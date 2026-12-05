CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude

TARGET = knapsack
SRCS = src/main.cpp src/backtracking.cpp src/branch_and_bound.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)