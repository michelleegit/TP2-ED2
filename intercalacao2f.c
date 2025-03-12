#include "intercalacao2f.h"

void reiniciaArquivos(FILE *fitasEntrada[]) {
    for (int i = 0; i < TAM; i++)
        rewind(fitasEntrada[i]);
}

void intercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida[], Heap *memP) {
    Aluno alunoTemp;
    char nomeArquivo[20];
    int cont = 0;
    double indices[TAM];
    int numFita, situacaoBloco, qntFitas = TAM, fitasVazias = 0;

    reiniciaArquivos(fitasEntrada);
    
    // Lê o primeiro aluno de cada fita e adiciona no heap e atribui o índice correto
    for (int i = 0; i < TAM; i++) {
        if (lerAluno(fitasEntrada[i], &alunoTemp)) {
            inserirHeap(memP, alunoTemp);
            indices[i] = alunoTemp.nota;
            printf("Entrou");
        }
        else {
            indices[i] = 101; // Marca como fita vazia
            fitasVazias++;
            printf("N]ao Entrou");
        }
    }
    
    // Enquanto ainda tiver fitas preenchidas
    while(fitasVazias < TAM){
    
        if(qntFitas != 0){
            // Retira o menor registro e salva na fita atual
            alunoTemp = removerHeap(memP);
            fprintf(fitaSaida[cont % TAM], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            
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
            // Se chegou no final do bloco atual, atualiza o índice e passa pra próxima fita
            else if(situacaoBloco == 2){
                indices[numFita] = 101;
                qntFitas--;
                cont++;
            }
            else{
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fita%d.txt", numFita + 1);
                fitasEntrada[numFita] = fopen(nomeArquivo, "w+");
                fitasVazias++;
            }
            
        }
        else {
            for (int j = 0; j < TAM; j++)
                fprintf(fitaSaida[cont % TAM], "#");
            qntFitas = TAM;
        
        }
    
    }
    fitasVazias = 0;
    cont = 0;
    for (int i = 0; i < TAM; i++) {
        rewind(fitaSaida[i]);
    }
    situacaoBloco = 1;
    
    while (situacaoBloco != 0)
    {
        while(situacaoBloco == 1){
            situacaoBloco = lerAluno(fitaSaida[cont % TAM], &alunoTemp);
            if (situacaoBloco == 1) {
                fprintf(fitasEntrada[cont % TAM], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            }
        }
        fprintf(fitasEntrada[cont % TAM], "#");
        cont++;
    }
}