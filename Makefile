CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
TARGET = cool_quoridor
SOURCES = src/main.c src/game.c src/display.c src/input.c

.PHONY: all build run clean

all: build

build:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: build
	./$(TARGET) 

clean:
	$(RM) $(TARGET)
