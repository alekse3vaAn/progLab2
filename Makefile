# macOS: make (uses the available C++ compiler); make CXX=clang++ is also supported.
CXX ?= clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude
SOURCES = main.cpp $(wildcard src/*.cpp)
TARGET = lr2_svg
.PHONY: all clean
all: $(TARGET)
$(TARGET): $(SOURCES) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
clean:
	rm -f $(TARGET)
