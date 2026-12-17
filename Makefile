# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -O2 -std=c++23

# Output binary name and source files
TARGET = HormarGame
SRC = "Hormar Game"/*.cpp

.PHONY: all run clean
.SILENT:

# Build the project
all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Build and run the project
run: all
	./$(TARGET)

# Remove compiled binary
clean:
	rm -f $(TARGET)