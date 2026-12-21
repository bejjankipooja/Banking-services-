CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wshadow -I.
SRC = $(wildcard *.c)
TARGET = bank

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
