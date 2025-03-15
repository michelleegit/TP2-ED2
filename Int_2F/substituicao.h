#ifndef SUBSTITUICAO_H
#define SUBSTITUICAO_H

#define TAM 3

#include <stdio.h>
#include <string.h>
#include "heap.h"

int lerAlunoTXT(FILE *arquivo, Aluno *aluno);
void selecaoPorSub(FILE *arquivo, Heap memP, FILE *fitasEntrada[]);

#endif //SUBSTITUICAO_H