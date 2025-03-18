#ifndef SUBSTITUICAO_H
#define SUBSTITUICAO_H

#include <stdio.h>
#include <string.h>
#include "heap.h"

int insereAlunoNoHeap(FILE *arquivo, Heap *memP, Aluno *alunoTemp);
void selecaoPorSub(FILE *arquivo, Heap memP, FILE *fitasEntrada[], int tam, int quantidade);

#endif //SUBSTITUICAO_H