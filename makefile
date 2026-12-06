CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = binary_tree
OBJECTS = main.o binary_tree.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c binary_tree.h
	$(CC) $(CFLAGS) -c main.c

binary_tree.o: binary_tree.c binary_tree.h
	$(CC) $(CFLAGS) -c binary_tree.c

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean