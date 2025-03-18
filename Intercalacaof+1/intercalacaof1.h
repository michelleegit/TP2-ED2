#ifndef INTERCALACAOF1_H
#define INTERCALACAOF1_H

#include "substituicao.h"
#include <stdbool.h>

int arquivoVazio(FILE *arquivo);
void IntercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP);
void redistribui(FILE *fitasEntrada[], FILE *fitaSaida);
void f1(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP);



#endif //INTERCALACAOF1_H