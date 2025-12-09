# Makefile for Snake Game

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = snake_game
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) highscore.txt

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run