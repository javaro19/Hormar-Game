# Compiler and flags
CXX = g++
BASEFLAGS = -Wall -Wextra -std=c++23

# Output binary name and source files
TARGET = HormarGame
SRC = "Hormar Game"/*.cpp

.PHONY: all debug release run run-debug clean
.SILENT:

# Default build is release
all: release

# Debug build
debug: CXXFLAGS = $(BASEFLAGS) -O0
debug:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Release build
release: CXXFLAGS = $(BASEFLAGS) -O2 -DNDEBUG
release:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Build and run (release)
run: release
	./$(TARGET)

# Build and run (Debug)
run-debug: debug
	./$(TARGET)

# Remove compiled binary
clean:
	rm -f $(TARGET)