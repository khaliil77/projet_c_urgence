CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
SOURCES = $(wildcard src/*.c)
TARGET = gestion_urgences

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o urgences.dat
