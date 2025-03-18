#include "intercalacaof1.h"
#include <stdio.h>
#include <stdlib.h>

#define TAM_P 19

void IntPolifasica(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP, bool continuar) {
    if (!continuar)
        return;
    fitaSaida = fopen("dadosOrdenados.txt", "w+");
    
    Aluno alunoTemp;
    char nomeArquivo[30];
    int cont = 0;
    double indices[TAM_P];
    int numFita, situacaoBloco, qntFitas = TAM_P, fitasVazias = 0;
    char c;

    reiniciaArquivos(fitasEntrada, TAM_P);
    
    // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto
    for (int i = 0; i < TAM_P; i++) {
        if (lerAlunoTXT(fitasEntrada[i], &alunoTemp)) {
            inserirHeap(memP, alunoTemp);
            indices[i] = alunoTemp.nota;
        }
        else {
            indices[i] = 101; // Marca como fita vazia
            qntFitas--;
            fitasVazias++;
        }
    }

    // Enquanto ainda tiver fitas preenchidas
    while(fitasVazias < TAM_P){
        // Se ainda possuir registros
        bool encher = true;
        for (int i = 0; i < TAM_P; i++)
            if(indices[i] != 101){
                encher = false;
                break;
            }

        if(encher)
            for (int i = 0; i < TAM_P; i++) 
                if (lerAlunoTXT(fitasEntrada[i], &alunoTemp)) {
                    inserirHeap(memP, alunoTemp);
                    indices[i] = alunoTemp.nota;
                }
        
        if(qntFitas != 0){
            // Retira o menor registro e salva na fita atual
            if (memP->tamanho != 0)
                alunoTemp = removerHeap(memP);
            else
                break;

            fprintf(fitaSaida, "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );

            // Determina de qual fita o último registro foi retirado
            for (int i = 0; i < TAM_P; i++)
                if(alunoTemp.nota == indices[i]){
                    numFita = i;
                    break;
                }
            
            // Lê o próximo registro da última fita
            situacaoBloco = lerAlunoTXT(fitasEntrada[numFita], &alunoTemp);

            // Se foi possível ler, insere registro no heap e atualiza o índice
            if(situacaoBloco == 1){
                inserirHeap(memP, alunoTemp);
                indices[numFita] = alunoTemp.nota;
            }
            // Se chegou no final do bloco atual, atualiza o índice
            else if(situacaoBloco == 2){
                indices[numFita] = 101;
                qntFitas--;
            }
            else{
                // Esvazia a fita caso tenha sido totalmente lida
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fitas/fita%d.txt", numFita + 1);
                fclose(fitasEntrada[numFita]);
                fitasEntrada[numFita] = fopen(nomeArquivo, "w+"); 
                if (fitasEntrada[numFita] == NULL) {
                    fprintf(stderr, "Erro ao reabrir o arquivo: %s\n", nomeArquivo);
                    exit(EXIT_FAILURE);
                }
                fitasVazias++;       
            }
            
        }
        else {
            qntFitas = TAM_P;
            fprintf(fitaSaida, "#");
            controle.numEscrita++;
        }
    
    }

    // Verifica se há mais de 1 bloco na fita de saída, se sim, continua o processo
    continuar = false;
    rewind(fitaSaida);
    controle.numLeitura++;
    while ((c = fgetc(fitaSaida)) != EOF) {
        if (c == '#') {
            continuar = true;
            break;
        }
    }

    // Continua intercalação
    if (continuar){
        fitasVazias = 0;
        cont = 0;
        rewind(fitaSaida);
        situacaoBloco = 1;
        
        // Enquanto não chega no final da fita
        while (situacaoBloco != 0)
        {
            // Continua enquanto há registros
            while (situacaoBloco == 1){
                situacaoBloco = lerAlunoTXT(fitaSaida, &alunoTemp);
                fprintf( fitasEntrada[cont % 19], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
                controle.numEscrita++;
            }
            // Se encontra o final de um bloco, passa para a próxima fita
            if (situacaoBloco == 2){
                cont++;
                if (cont >= TAM_P){
                    fprintf(fitasEntrada[cont % 19], "#");
                    controle.numEscrita++;
                }
                
                situacaoBloco = 1;
            }
        } 
    }

    // Recursão
    IntPolifasica(fitasEntrada, fitaSaida, memP, continuar);
}

void mainPolifasica(FILE *arquivo, int quantidade){
    Heap memPrinc;
    inicializarHeap(&memPrinc);

    FILE *fitasEntrada[TAM_P];  // Array de ponteiros para arquivos
    FILE *fitaSaida;   // Array de ponteiros para arquivos de saída
    char nomeArquivo[30];     // Buffer para armazenar o nome do arquivo

    for (int j = 0; j < TAM_P; j++) {
        sprintf(nomeArquivo, "fitas/fita%d.txt", j + 1);  // Caminho do arquivo
        // Tenta abrir o arquivo para leitura
        fitasEntrada[j] = fopen(nomeArquivo, "w+");
        // Se o arquivo não existir, cria o arquivo
        fitasEntrada[j] = fopen(nomeArquivo, "w+");  // Abre para escrita, cria o arquivo
        if (fitasEntrada[j] == NULL){
            perror("Erro ao criar o arquivo");
            return;
        }
    }

    selecaoPorSub(arquivo, memPrinc, fitasEntrada, TAM_P, quantidade);

    fitaSaida = fopen("dadosOrdenados.txt", "w+");

    IntPolifasica(fitasEntrada, fitaSaida, &memPrinc, true);

    for (int j = 0; j < TAM_P; j++) 
        if (fitasEntrada[j] != NULL)
            fclose(fitasEntrada[j]);
    fclose(fitaSaida);    
}