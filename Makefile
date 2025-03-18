CC = gcc
CFLAGS = -ggdb -O0 -Wall -Wextra -std=c99
OBJ = heap.o substituicao.o intercalacao2f.o main.o utilidades.o qSort.o intercalacaof1.o
TARGET = ordena
VALGRIND_TARGET = int2f_valgrind

@all: $(TARGET) clean 

OBJ = heap.o substituicao.o main.o intercalacao2f.o intercalacaof1.o utilidades.o qSort.o

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

intercalacao2f.o: intercalacao2f.c intercalacao2f.h
	$(CC) $(CFLAGS) -c intercalacao2f.c

intercalacaof1.o: intercalacaof1.c intercalacaof1.h
	$(CC) $(CFLAGS) -c intercalacaof1.c

$(VALGRIND_TARGET): $(OBJ)
	$(CC) $(CFLAGS) -g -o $(VALGRIND_TARGET) $(OBJ)

heap.o: heap.c heap.h
	$(CC) $(CFLAGS) -c heap.c

substituicao.o: substituicao.c substituicao.h
	$(CC) $(CFLAGS) -c substituicao.c

main.o: main.c heap.h substituicao.h utilidades.h qSort.h
	$(CC) $(CFLAGS) -c main.c

utilidades.o: utilidades.c utilidades.h
	$(CC) $(CFLAGS) -c utilidades.c

qSort.o: qSort.c qSort.h
	$(CC) $(CFLAGS) -c qSort.c

val: $(OBJ)
	$(CC) -g -o exeval heap.c substituicao.c main.c intercalacao2f.c intercalacaof1.o utilidades.c qSort.c -lm -Wall

valrun: val
	valgrind --leak-check=full --track-origins=yes -s ./int2f

clean:
ifeq ($(OS),Windows_NT)
	del /Q $(OBJ)
	del /Q fitas\*
else
	rm -f $(OBJ)
	rm -f fitas/*
endif

run: all
	./$(TARGET)

.PHONY: all clean