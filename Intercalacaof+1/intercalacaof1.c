#include "intercalacaof1.h"

void reiniciaArquivos(FILE *fitasEntrada[]) {

    for (int i = 0; i < 19; i++)
        rewind(fitasEntrada[i]);
    
}

void intercalaBlocos(FILE *fitasEntrada[], FILE *fitaSaida, Heap *memP) {
    double indices[19];
    Aluno alunoTemp;
    int numFita, blockSituation, qntFitas = 19;
    qntFitas--;
    char nomeArquivo[20];


    reiniciaArquivos(fitasEntrada);
    // Ler as fitas de entrada e gerar blocos na fita de saída EM LOOP!!!
    
    for (int i = 0; i < 19; i++)
    {
        lerAluno(fitasEntrada[i], &alunoTemp);
        inserirHeap(&memP, alunoTemp);
        indices[i] = alunoTemp.nota;
    }
    
    while(){
    
        if(memP->tamanho == qntFitas){
            alunoTemp = removerHeap(&memP);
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
            }
            else{
                indices[numFita] = 101;
                qntFitas--;
                sprintf(nomeArquivo, "fita%d.txt", numFita);
                fitasEntrada[numFita] = freopen(nomeArquivo, "w+", fitasEntrada[numFita]);
            }
            
        }
        
    }

} 



/*
1- 5, 7, 8   |3, 4
2- 3, 12, 16 |6, 9
3- 9, 10, 11 |2

heap  - 7, 9, 12
saida - 3, 5, 7, 9,8, 9, 10, 11, 12, 16 | 2, 3, 4, 6, 9
*/