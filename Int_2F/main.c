#include <stdio.h>
#include <io.h>
#include "stdbool.h"
#include "heap.h"
#include "substituicao.h"
#include "intercalacao2f.h"

int main(){
    Heap memPrinc;
    inicializarHeap(&memPrinc);

    FILE* arquivo = fopen("dados.txt", "r");
    if (arquivo == NULL){
        perror("Não foi possível abrir o arquivo");
        return 1;
    }

    FILE *fitasEntrada[TAM];  // Array de ponteiros para arquivos
    FILE *fitasSaida[TAM];    // Array de ponteiros para arquivos de saída
    char nomeArquivo[30];     // Buffer para armazenar o nome do arquivo

    for (int j = 0; j < TAM; j++) {
        sprintf(nomeArquivo, "fitas/fita%d.txt", j + 1);  // Caminho do arquivo

        // Tenta abrir o arquivo para leitura
        fitasEntrada[j] = fopen(nomeArquivo, "w+");

        // Se o arquivo não existir, cria o arquivo
        if (fitasEntrada[j] == NULL) {
            printf("Arquivo %s não encontrado. Criando o arquivo...\n", nomeArquivo);

            fitasEntrada[j] = fopen(nomeArquivo, "w+");  // Abre para escrita, cria o arquivo
            if (fitasEntrada[j] == NULL)
                perror("Erro ao criar o arquivo");
            else 
                printf("Arquivo %s criado com sucesso!\n", nomeArquivo);
                
        }
        else
            printf("Arquivo %s aberto com sucesso!\n", nomeArquivo);
    }

    selecaoPorSub(arquivo, memPrinc, fitasEntrada);

    // Remove o caractere '#' do final de cada fita de entrada, se existir
    // for (int j = 0; j < TAM; j++) {
    //     fseek(fitasEntrada[j], -1, SEEK_END);  // Move o ponteiro para o penúltimo caractere
    //     char ch;
    //     fread(&ch, sizeof(char), 1, fitasEntrada[j]);  // Lê o último caractere
    //     if (ch == '#') {
    //         fseek(fitasEntrada[j], -1, SEEK_END);  // Move o ponteiro para o penúltimo caractere novamente
    //         _chsize(_fileno(fitasEntrada[j]), ftell(fitasEntrada[j]));  // Trunca o arquivo para remover o último caractere
    //     }
    //     rewind(fitasEntrada[j]);  // Volta o ponteiro para o início do arquivo
    // }

    // Inicializa fitas de saída
    for (int j = 0; j < TAM; j++) {
        sprintf(nomeArquivo, "fitas/fita%d.txt", j + 10 + 1);
        fitasSaida[j] = fopen(nomeArquivo, "w+");
        if (fitasSaida[j] == NULL) {
            perror("Erro ao criar o arquivo de saída");
            return 1;
        }
    }

    Intercalacao(fitasEntrada, fitasSaida, &memPrinc, true);

    fclose(arquivo);
    for (int j = 0; j < TAM; j++) {
        if (fitasEntrada[j] != NULL)
            fclose(fitasEntrada[j]);
        if (fitasSaida[j] != NULL)
            fclose(fitasSaida[j]);
    }

    return 0;
}