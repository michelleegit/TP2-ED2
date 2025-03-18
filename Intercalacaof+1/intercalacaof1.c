#include "intercalacaof1.h"
#include <stdio.h>
#include <stdlib.h>

char tecla;

// Função para verificar se um arquivo está vazio
int arquivoVazio(FILE *arquivo) {
    fseek(arquivo, 0, SEEK_END);
    long tamanho = ftell(arquivo);
    fseek(arquivo, 0, SEEK_SET); // Retorna o ponteiro para o início do arquivo
    return tamanho == 0;
}

void reiniciaArquivos(FILE *fitasEntrada[]) {
    for (int i = 0; i < TAM; i++)
        rewind(fitasEntrada[i]);
}



/* void Intercalacao(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP) {
    //bool acabou = true;
    //for (int i = 1; i < TAM; i++)
    //    if (!arquivoVazio(fitasEntrada[i])) 
    //        cheio = true;
    

    Aluno alunoTemp;
    char nomeArquivo[30];
    int cont = 0;
    double indices[TAM];
    int numFita, situacaoBloco, qntFitas = TAM, fitasVazias = 0;

    reiniciaArquivos(fitasEntrada);
    
    // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto

    for (int i = 0; i < TAM; i++) {
        if (lerAluno(fitasEntrada[i], &alunoTemp)) {
            inserirHeap(memP, alunoTemp);
            indices[i] = alunoTemp.nota;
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

            fprintf(fitaSaida, "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            fflush(fitaSaida);

            // Determina de qual fita o último registro foi retirado
            for (int i = 0; i < TAM; i++)
                if(alunoTemp.nota == indices[i]){
                    numFita = i;
                    break;
                }
            
            // Lê o próximo registro da última fita
            situacaoBloco = lerAluno(fitasEntrada[numFita], &alunoTemp);

            // Se foi possível ler, insere registro no heap e atualiza o índice
            if(situacaoBloco == 1){
                inserirHeap(memP, alunoTemp);
                indices[numFita] = alunoTemp.nota;
            }
            // Se chegou no final do bloco atual, atualiza o índice
            else if(situacaoBloco == 2){
                indices[numFita] = 101;
                qntFitas--;
                //printf("mudou de bloco fita %d\n", numFita+1);
            }
            else{
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fita%d.txt", numFita + 1);
                fclose(fitasEntrada[numFita]);
                fitasEntrada[numFita] = fopen(nomeArquivo, "w+"); 
                fitasVazias++;
                
            }
            
        }
        else {
            qntFitas = TAM;
            cont++;
            if (cont >= TAM){
                fprintf(fitaSaida, "#");
                //acabou = false;
            }

            
        }
    
    }

    printf("teste\n");
    fitasVazias = 0;
    cont = 0;
    rewind(fitaSaida);
    situacaoBloco = 1;
    
    while ( situacaoBloco != 0 )
    {
        while(situacaoBloco == 1){
            situacaoBloco = lerAluno(fitaSaida, &alunoTemp);
            fprintf( fitasEntrada[cont % 19], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            
        }
        if(situacaoBloco == 2){
            fprintf(fitasEntrada[cont % 19], "#");
            cont++;
            situacaoBloco = 1;
        }
    } 
    
} */

void IntercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP){
    Aluno alunoTemp;
    char nomeArquivo[30];
    int cont = 0;
    double indices[TAM];
    int numFita, situacaoBloco, qntFitas = TAM, fitasVazias = 0;

    reiniciaArquivos(fitasEntrada);
    
    // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto

    for (int i = 0; i < TAM; i++) {
        if (lerAluno(fitasEntrada[i], &alunoTemp)) {
            inserirHeap(memP, alunoTemp);
            indices[i] = alunoTemp.nota;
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

            fprintf(fitaSaida, "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            fflush(fitaSaida);

            // Determina de qual fita o último registro foi retirado
            for (int i = 0; i < TAM; i++)
                if(alunoTemp.nota == indices[i]){
                    numFita = i;
                    break;
                }
            
            // Lê o próximo registro da última fita
            situacaoBloco = lerAluno(fitasEntrada[numFita], &alunoTemp);

            // Se foi possível ler, insere registro no heap e atualiza o índice
            if(situacaoBloco == 1){
                inserirHeap(memP, alunoTemp);
                indices[numFita] = alunoTemp.nota;
            }
            // Se chegou no final do bloco atual, atualiza o índice
            else if(situacaoBloco == 2){
                indices[numFita] = 101;
                qntFitas--;
                //printf("mudou de bloco fita %d\n", numFita+1);
            }
            else{
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fita%d.txt", numFita + 1);
                fclose(fitasEntrada[numFita]);
                fitasEntrada[numFita] = fopen(nomeArquivo, "w+"); 
                fitasVazias++;
                
            }
            
        }
        else {
            qntFitas = TAM;
            cont++;
            if (cont >= TAM){
                fprintf(fitaSaida, "#");
                //acabou = false;
            }

            
        }
    
    }
}

void redistribui(FILE *fitasEntrada[], FILE *fitaSaida){
    int cont = 0;
    rewind(fitaSaida);
    int situacaoBloco = 1;
    Aluno alunoTemp;
    
    while ( situacaoBloco != 0 )
    {
        while(situacaoBloco == 1){
            situacaoBloco = lerAluno(fitaSaida, &alunoTemp);
            fprintf( fitasEntrada[cont % 19], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            
        }
        if(situacaoBloco == 2){
            fprintf(fitasEntrada[cont % 19], "#");
            cont++;
            situacaoBloco = 1;
        }
    } 
  
}

void f1(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP){
    bool terminou = false;
    while(!terminou){
        IntercalaBlocos(fitasEntrada, fitaSaida, memP);
        redistribui(fitasEntrada, fitaSaida);
        if(arquivoVazio(fitasEntrada[0])){
            terminou = true;
        }
    }
    printf("Intercalação concluída!\n");
}

