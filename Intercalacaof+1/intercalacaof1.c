#include "intercalacaof1.h"

void reiniciaArquivos(FILE *fitasEntrada[]) {
    for (int i = 0; i < 19; i++)
        rewind(fitasEntrada[i]);
}

void intercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP) {
    double indices[19];
    Aluno alunoTemp;
    int numFita, blockSituation, qntFitas = 19, fitasVazias = 0;
    char nomeArquivo[20];

    reiniciaArquivos(fitasEntrada);

    for (int i = 0; i < 19; i++) {
        if(lerAluno(fitasEntrada[i], &alunoTemp)){
            inserirHeap(memP, alunoTemp);
            indices[i] = alunoTemp.nota;
        }
        else 
            printf("erro ao ler\n");
    }
    
    while(fitasVazias < 19){// esse aqui
    
        if(qntFitas == 0){
            fprintf( fitaSaida, "#");
            qntFitas = 19;
            break;
        }else {
            alunoTemp = removerHeap(memP);
            fprintf( fitaSaida, "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            for (int i = 0; i < 19; i++){
                if(alunoTemp.nota == indices[i]){
                    numFita = i;
                    break;
                }
            }
            blockSituation = lerAluno(fitasEntrada[numFita], &alunoTemp);
        
            if(blockSituation == 1){
                inserirHeap(memP, alunoTemp);
                indices[numFita] = alunoTemp.nota;
            }
            else if(blockSituation == 2){
                indices[numFita] = 101;
                qntFitas--;
                printf("Acabou o bloco %d\n", numFita);
            }
            else{
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fita%d.txt", numFita + 1);
                fitasEntrada[numFita] = freopen(nomeArquivo, "w+", fitasEntrada[numFita]);
                fitasVazias++;
                printf("Acabou a fita %d\n", numFita);
            }

        }
    
    } 
/*     fitasVazias = 0;
    int cont = 0;
    rewind(fitaSaida);
    blockSituation = 1;
    
    while ( blockSituation != 0 )
    {
        while(blockSituation == 1){
            blockSituation = lerAluno(fitaSaida, &alunoTemp);
            fprintf( fitasEntrada[cont % 19], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            
        }
        fprintf(fitasEntrada[cont % 19], "#");
        cont++;
    } */
    
}