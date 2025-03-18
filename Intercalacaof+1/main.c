
#include "heap.h"
#include "substituicao.h"
#include "intercalacaof1.h"

int main() {
    
    Heap memP;

    FILE *arquivo = fopen("PROVAO.TXT", "r");
    FILE *fitasEntrada[TAM];  // Array de ponteiros para arquivos
    FILE *fitaSaida;
    char nomeArquivo[30];     // Buffer para armazenar o nome do arquivo

    for (int j = 0; j < TAM; j++) {
        sprintf(nomeArquivo, "fita%d.txt", j + 1);  // Caminho do arquivo

        // Tenta abrir o arquivo para leitura
        fitasEntrada[j] = fopen(nomeArquivo, "w+");

        // Se o arquivo não existir, cria o arquivo
        if (fitasEntrada[j] == NULL) {
            printf("Arquivo %s não encontrado. Criando o arquivo...\n", nomeArquivo);
            fitasEntrada[j] = fopen(nomeArquivo, "w+");  // Abre para escrita, cria o arquivo
            if (fitasEntrada[j] == NULL) {
                perror("Erro ao criar o arquivo");
            } else {
                printf("Arquivo %s criado com sucesso!\n", nomeArquivo);
            }
        } else {
            printf("Arquivo %s aberto com sucesso!\n", nomeArquivo);
        }
    }
    fitaSaida = fopen("fitaSaida.txt", "w+");

    //int i = 0;

    selecaoPorSub(arquivo, memP, fitasEntrada);
    printf("chegou aqui");
    f1(fitasEntrada, fitaSaida, &memP);
    

    fclose(arquivo);

         // Fechar oss arquivos abertos
        for (int j = 0; j < TAM; j++) {
            if (fitasEntrada[j] != NULL) {
                fclose(fitasEntrada[j]);
            }
        }
 
    fclose(fitaSaida);    
    return 0;
}




