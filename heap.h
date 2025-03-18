#ifndef HEAP_H
#define HEAP_H

#include <stdio.h>
#include "utilidades.h"

#define TAM_H 20

typedef struct {
    Aluno dados[TAM_H];
    int tamanho;
} Heap;

void inicializarHeap(Heap *heap);
void heapRefaz(Heap *heap, int indice);
void trocar(Aluno *a, Aluno *b);
void inserirHeap(Heap *heap, Aluno novo);
Aluno removerHeap(Heap *heap);
void imprimirHeap(Heap *heap);

#endif // HEAP_H