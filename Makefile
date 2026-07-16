CC=gcc
CFLAGS=-Wall -Wextra -Wpedantic -g

TARGET=glyph
SOURCES=src/main.c src/parser.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
