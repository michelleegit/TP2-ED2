#ifndef INTERCALACAO2F_H
#define INTERCALACAO2F_H

#include "substituicao.h"
#include <stdbool.h>

void intercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida[], Heap *memP);
void reiniciaArquivos(FILE *fitasEntrada[]);

#endif //INTERCALACAO2F_H