CXX      = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g
CPPFLAGS += $(shell pkg-config --cflags raylib)
LDLIBS   += $(shell pkg-config --libs raylib)

SRC := $(wildcard src/*.cpp)
OBJ := $(SRC:src/%.cpp=build/%.o)
DEP := $(OBJ:%.o=%.d)

all: build/game

build/game: $(OBJ)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

run: build/game
	./build/game

clean:
	rm -rf build/*

-include $(DEP)

.PHONY: all build run clean
