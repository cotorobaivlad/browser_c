EXEC = tema1
SRC = main.c func.c init.c free.c
HEADERS = structuri.h
CC = gcc
CFLAGS = -Wall -Wextra -g

all: build

build: $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(EXEC)

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f $(EXEC) *.o

.PHONY: all build run clean
