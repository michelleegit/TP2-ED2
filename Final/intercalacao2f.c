#include "intercalacao2f.h"
#include <stdio.h>
#include <stdlib.h>

// Função para verificar se um arquivo está vazio
int arquivoVazio(FILE *arquivo) {
    fseek(arquivo, 0, SEEK_END);
    long tamanho = ftell(arquivo);
    fseek(arquivo, 0, SEEK_SET); // Retorna o ponteiro para o início do arquivo

    controle.numLeitura++;

    return tamanho == 0;
}

void reiniciaArquivos(FILE *fitasEntrada[]) {
    for (int i = 0; i < TAM; i++)
        rewind(fitasEntrada[i]);
}

void Intercalacao(FILE *fitasEntrada[], FILE *fitaSaida[], Heap *memP, bool entrada) {
    // Encerra a recursão caso haja apenas a primeira fita com dados
    bool cheio = false;
    for (int i = 1; i < TAM; i++)
        if (!arquivoVazio(fitasEntrada[i])) 
            cheio = true;
    
    if (cheio == false)
        return;

    Aluno alunoTemp;
    char nomeArquivo[20];
    int cont = 0;
    double indices[TAM];
    int numFita, situacaoBloco, qntFitas = TAM, fitasVazias = 0;

    reiniciaArquivos(fitasEntrada);
    
    // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto
    for (int i = 0; i < TAM; i++) {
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
    while(fitasVazias < TAM){
        if(qntFitas != 0){
            // Retira o menor registro e salva na fita atual
            if (memP->tamanho != 0)
                alunoTemp = removerHeap(memP);
            else{
                break;
            }

            fprintf(fitaSaida[cont % TAM], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            controle.numEscrita++;

            // Determina de qual fita o último registro foi retirado
            for (int i = 0; i < TAM; i++)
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
                indices[numFita] = 101;
                qntFitas--;
                if(entrada)
                    sprintf(nomeArquivo, "fitas/fita%d.txt", numFita + 1);
                else
                    sprintf(nomeArquivo, "fitas/fita%d.txt", numFita + 10 + 1);
                fitasEntrada[numFita] = fopen(nomeArquivo, "w+");
                fitasVazias++;
            }
            
        }
        else {
            qntFitas = TAM;
            cont++;
            if (cont >= TAM){
                fprintf(fitaSaida[cont % TAM], "#");
                controle.numEscrita++;
            }

            // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto
            for (int i = 0; i < TAM; i++)
                if (lerAlunoTXT(fitasEntrada[i], &alunoTemp)) {
                    inserirHeap(memP, alunoTemp);
                    indices[i] = alunoTemp.nota;
                }
                else {
                    indices[i] = 101; // Marca como fita vazia
                    qntFitas--;
                }
            }
    
    }

    Intercalacao(fitaSaida, fitasEntrada, memP, !entrada);
}

void Intercalacao2F(FILE *arquivo, int quantidade){
    Heap memPrinc;
    inicializarHeap(&memPrinc);

    FILE *fitasEntrada[TAM];  // Array de ponteiros para arquivos
    FILE *fitasSaida[TAM];    // Array de ponteiros para arquivos de saída
    char nomeArquivo[30];     // Buffer para armazenar o nome do arquivo

    for (int j = 0; j < TAM; j++) {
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

    // Realiza a separação do arquivo principal nas fitas
    selecaoPorSub(arquivo, memPrinc, fitasEntrada, TAM, quantidade);

    // Inicializa fitas de saída
    for (int j = 0; j < TAM; j++) {
        sprintf(nomeArquivo, "fitas/fita%d.txt", j + TAM + 1);
        fitasSaida[j] = fopen(nomeArquivo, "w+");
        if (fitasSaida[j] == NULL) {
            perror("Erro ao criar o arquivo de saída");
            return;
        }
    }

    Intercalacao(fitasEntrada, fitasSaida, &memPrinc, true);

    // Cria o arquivo ordenado organizado na pasta principal
    if (!arquivoVazio(fitasEntrada[0]))
        rename("fitas/fita1.txt", "../dadosOrdenados.txt");
    else
        rename("fitas/fita11.txt", "../dadosOrdenados.txt");

    // Fecha todas as fitas
    for (int j = 0; j < TAM; j++) {
        if (fitasEntrada[j] != NULL)
            fclose(fitasEntrada[j]);
        if (fitasSaida[j] != NULL)
            fclose(fitasSaida[j]);
    }
}