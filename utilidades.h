#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

typedef struct{
    long int numinsc;
    double nota;
    char estado[3];
    char cidade[51];
    char curso[31];
}Aluno;

typedef struct{
    long numLeitura;
    long numEscrita;
    long numComparacoes;
    clock_t tempoInicio;
    clock_t tempoFinal;
} Estatisticas;

extern Estatisticas controle;

void limpaTerminal();
void inicializaControle(Estatisticas *controle);
void imprimeControle(Estatisticas controle);
void imprimeAluno(Aluno aluno);
int lerAlunoTXT(FILE *arquivo, Aluno *aluno);
bool verificaArgumentos(int argc, char *argv[]);
FILE* abreArquivo(int situacao, char *nomeArquivo);
int arquivoVazio(FILE *arquivo);
void reiniciaArquivos(FILE *fitasEntrada[], int tam);

#endif