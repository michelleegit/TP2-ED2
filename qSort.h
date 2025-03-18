#ifndef QSORT_H
#define QSORT_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "utilidades.h"

#define TAM_AREA 10

typedef Aluno TipoRegistro;

typedef struct {
    TipoRegistro tamArea[TAM_AREA];
    int numCelOcupadas;
} TipoArea;

TipoArea inicializaArea();
void insertionsort(TipoRegistro area[TAM_AREA], int numRegistros);
void InsereItem(TipoRegistro UltLido, TipoArea *Area);
int ObterNumCelOcupadas(TipoArea *area);
void RetiraUltimo(TipoArea *area, TipoRegistro *R);
void RetiraPrimeiro(TipoArea *area, TipoRegistro *R);
void InserirArea(TipoArea *Area, TipoRegistro *UltLido, int *NRArea);
void RetiraMax(TipoArea *Area, TipoRegistro *R, int *NRArea);
void RetiraMin(TipoArea *Area, TipoRegistro *R, int *NRArea);
void LeSup(FILE **ArqLEs, TipoRegistro *UltLido, int *Ls, short *OndeLer);
void LeInf(FILE **ArqLi, TipoRegistro *UltLido, int *Li, short *OndeLer);
void EscreveMin(FILE **ArqEi, TipoRegistro R, int *Ei);
void EscreveMax(FILE **ArqLEs, TipoRegistro R, int *Es);
void Particao(FILE **ArqLi, FILE **ArqEi, FILE **ArqLEs, TipoArea Area, int Esq, int Dir, int *i, int *j);
void QuickSortExterno(FILE **ArqLi, FILE **ArqEi, FILE **ArqLEs, int Esq, int Dir);
void QSort(FILE *arqTxt, int quantidade);

#endif // QSORT_H