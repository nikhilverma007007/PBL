CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -pedantic
TARGET = ev_planner

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
