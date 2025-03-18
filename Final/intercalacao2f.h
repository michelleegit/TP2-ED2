#ifndef INTERCALACAO2F_H
#define INTERCALACAO2F_H

#include "substituicao.h"
#include <stdbool.h>

#define TAM 10

int arquivoVazio(FILE *arquivo);
void Intercalacao(FILE *fitasEntrada[], FILE *fitaSaida[], Heap *memP, bool entrada);

void Intercalacao2F(FILE *arquivo, int quantidade);

#endif //INTERCALACAO2F_H