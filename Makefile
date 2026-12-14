CXX      ?= g++
CXXFLAGS := -std=c++17 -O3 -Wall -Wextra -pedantic
SRC      := $(wildcard src/*.cpp)
HDR      := $(wildcard src/*.hpp)

all: lzw_tool

lzw_tool: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

test: lzw_tool
	bash tests/run_tests.sh

clean:
	rm -f lzw_tool

.PHONY: all test clean
