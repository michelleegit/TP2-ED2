#ifndef INTERCALACAO2F_H
#define INTERCALACAO2F_H

#include "substituicao.h"
#include <stdbool.h>

#define TAM 10

void Int2F(FILE *fitasEntrada[], FILE *fitaSaida[], Heap *memP, bool entrada);
void main2F(FILE *arquivo, int quantidade);

#endif //INTERCALACAO2F_H