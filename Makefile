CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = mini-shell

all:
	$(CC) $(CFLAGS) main.c -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)