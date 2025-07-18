CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = tictactoe
SRCS = tictactoe.cpp players.cpp helper.cpp  # All .cpp files here

# Magic one-liner (no manual .o files, no header tracking)
all:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)