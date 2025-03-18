CC = gcc
CFLAGS = -ggdb -O0 -Wall -Wextra -std=c99
OBJ = heap.o substituicao.o intercalacaof1.o main.o
TARGET = programa
VALGRIND_TARGET = programa_valgrind

all: $(TARGET) clean 

OBJ = heap.o substituicao.o main.o intercalacaof1.o

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

intercalacaof1.o: intercalacaof1.c intercalacaof1.h
	$(CC) $(CFLAGS) -c intercalacaof1.c

$(VALGRIND_TARGET): $(OBJ)
	$(CC) $(CFLAGS) -g -o $(VALGRIND_TARGET) $(OBJ)

heap.o: heap.c heap.h
	$(CC) $(CFLAGS) -c heap.c

substituicao.o: substituicao.c substituicao.h
	$(CC) $(CFLAGS) -c substituicao.c

main.o: main.c heap.h substituicao.h
	$(CC) $(CFLAGS) -c main.c

val: $(OBJ)
	$(CC) -g -o exeval heap.c substituicao.c main.c intercalacaof1.c -lm -Wall

valrun: val
	valgrind --leak-check=full --track-origins=yes -s ./programa

clean:
ifeq ($(OS),Windows_NT)
	del /Q $(OBJ)
	del /Q fitas\*
else
	rm -f $(OBJ)
	rm -f fitas/*
endif

run: all
	./programa

.PHONY: all clean