# Compiler and flags
CXX := g++
CXXFLAGS := -Wall -Wextra -std=c++17

# Source files
MAIN := ticktacknow.cpp
AI_HEADER := Ai.hpp

# Player variables
PLAYER1_SRC := 
PLAYER1_HEADER := Di.hpp
PLAYER2_SRC := 
PLAYER2_HEADER := ctu2471.hpp

# Output
TARGET := ticktacknow

# All source files
SRCS := $(MAIN) $(PLAYER1_SRC) $(PLAYER2_SRC)
HEADERS := $(AI_HEADER) $(PLAYER1_HEADER) $(PLAYER2_HEADER)

# Default target
all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

