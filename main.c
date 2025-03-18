#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "substituicao.h"
#include "intercalacao2f.h"
#include "intercalacaof1.h"
#include "qSort.h"

// Escolhe o método especificado
void Ordenacao(FILE *arquivo, int metodo, int quantidade){

    switch (metodo){
        case 1:
            printf("\n\033[0;32mINTERCALACAO 2F\033[0m\n");
            main2F(arquivo, quantidade);
            break;
        case 2:
            printf("\n\033[0;32mINTERCALACAO F+1\033[0m\n");
            mainPolifasica(arquivo, quantidade);
            break;
        case 3:
            printf("\n\033[0;32mQUICK SORT\033[0m\n");
            QSort(arquivo, quantidade);
            break;
    }
}

int main(int argc, char *argv[]) {
    // Verifica se o número de argumentos está correto
    if (!verificaArgumentos(argc, argv)) {
        printf("Uso: ordena <método> <quantidade> <situação> [-P]\n");
        return 1;
    }

   // Lê os argumentos da linha de comando
    int metodo =        atoi(argv[1]);
    int quantidade =    atoi(argv[2]);
    int situacao =      atoi(argv[3]);
    bool printChaves =  (argc == 5 && strcmp(argv[4], "[-P]") == 0);

    // Abre o arquivo correto
    char nomeArquivo[17];
    FILE* arquivo = abreArquivo(situacao, nomeArquivo);
    if(arquivo == NULL)
        return 2;

    controle.tempoInicio = clock();

    // Pesquisa de acordo com os parâmetros e retorna se foi bem sucedida
    Ordenacao(arquivo, metodo, quantidade);

    controle.tempoFinal = clock();

    if (printChaves){
        Aluno alunoTemp;
        FILE *ordenado = fopen("dadosOrdenados.txt", "r");
        
        printf("\nARQUIVO ORIGINAL:\n");
        for (int i = 0; i < 20; i++){
            lerAlunoTXT(arquivo, &alunoTemp);
            imprimeAluno(alunoTemp);
        }

        rewind(ordenado);
        printf("\nARQUIVO ORDENADO:\n");
        for (int i = 0; i < 20; i++){
            lerAlunoTXT(ordenado, &alunoTemp);
            imprimeAluno(alunoTemp);
        }
    }

    // Variáveis de teste
    printf("\n\033[1;34m== ORDENACAO ==\033[0m\n");
    imprimeControle(controle);
    printf("\n");

    fclose(arquivo);
    return 0;
}

