CXX ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -pedantic
INCLUDES = -Iinclude
SOURCES = src/main.cpp src/lexer.cpp src/token.cpp
TARGET = cyc.exe

all: $(TARGET)

$(TARGET): $(SOURCES) include/cyberlang/lexer.h include/cyberlang/token.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET:.exe=)

.PHONY: all clean
