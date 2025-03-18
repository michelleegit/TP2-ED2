#include "substituicao.h"
#include "heap.h"

int insereAlunoNoHeap(FILE *arquivo, Heap *memP, Aluno *alunoTemp){
    int status = lerAlunoTXT(arquivo, alunoTemp);

    if (status != 1)
        alunoTemp->nota = -1;

    inserirHeap(memP, *alunoTemp);
    return status;
}

void selecaoPorSub(FILE *arquivo, Heap memP, FILE *fitasEntrada[], int tam, int quantidade){
    Aluno alunoTemp;
    double notaInserida = -1; 
    int i = 0;

    // Lê n alunos e insere no heap
    for(int i = 0; i < tam; i++) 
        insereAlunoNoHeap(arquivo, &memP, &alunoTemp);

    // Enquanto heap possuir itens
    while (memP.tamanho != 0 && quantidade > 0) {
        controle.numComparacoes++;
        if (memP.dados[0].nota > 100){      // Se o menor item estiver marcado, todos estão
            for (int j = 0; j < tam; j++ )  
                memP.dados[j].nota -= 101;  // Desmarca todas as demais notas
            
            notaInserida = -1;

            // Se for escrever mais blocos, add o caracter especial
            i++;
            if (i >= tam){
                fprintf(fitasEntrada[i % tam], "#");
                controle.numEscrita++;
            }
        }

        controle.numComparacoes++;
        // Checa se a nota atual é maior que a inserida anteriormente
        if (memP.dados[0].nota >= notaInserida) {
            // Retirar o aluno com menor nota e inserir no bloco
            alunoTemp = removerHeap( &memP );
            fprintf(fitasEntrada[i % tam], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );
            controle.numEscrita++;

            notaInserida = alunoTemp.nota;

            // Adiciona +1 aluno do arquivo no heap
            if(lerAlunoTXT(arquivo, &alunoTemp))
                inserirHeap(&memP, alunoTemp);

            quantidade--;            
        }
        // Marca a nota se for maior que a última inserida
        else {
            memP.dados[0].nota += 101;
            heapRefaz(&memP, 0 );
        } 
    }
}