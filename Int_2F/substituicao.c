#include "substituicao.h"
#include "heap.h"

int lerAlunoTXT(FILE *arquivo, Aluno *aluno){
    char c;
    if((c = fgetc(arquivo)) == '#')
        return 2;   //Fim do bloco atual
    
    // Extrai os dados corretamente com fscanf (ou sscanf)
    ungetc(c, arquivo);
    if(fscanf( arquivo, "%ld %lf %2s %50[^\n] %30[^\n]", 
           &aluno->numinsc, 
           &aluno->nota, 
           aluno->estado, 
           aluno->cidade, 
           aluno->curso ) != EOF)

        return 1;  // Leitura bem-sucedida
    else    
        return 0;  // Fim do arquivo
}

void selecaoPorSub(FILE *arquivo, Heap memP, FILE *fitasEntrada[]){
    Aluno alunoTemp;
    double notaInserida = -1; 
    int i = 0;

    // Lê n alunos e insere no heap
    for(int i = 0; i < TAM; i++) 
        if(lerAlunoTXT(arquivo, &alunoTemp))
            inserirHeap(&memP, alunoTemp);

    // Enquanto heap possuir itens
    while (memP.tamanho != 0) {
        if (memP.dados[0].nota > 100){      // Se o menor item estiver marcado, todos estão
            for (int j = 0; j < TAM; j++ )  
                memP.dados[j].nota -= 101;  // Desmarca todas as demais notas
            
            notaInserida = -1;

            i++;
            if (i >= TAM)
                fprintf(fitasEntrada[i % TAM], "#");
        
        }
        
        // Checa se a nota atual é maior que a inserida anteriormente
        if (memP.dados[0].nota >= notaInserida) {
            // Retirar o aluno com menor nota e inserir no bloco
            alunoTemp = removerHeap( &memP );
            fprintf(fitasEntrada[i % TAM], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );

            notaInserida = alunoTemp.nota;

            if(lerAlunoTXT(arquivo, &alunoTemp)){
                inserirHeap(&memP, alunoTemp);
            }
        }
        
        // Marca a nota maior que a última inserida
        else {
            memP.dados[0].nota += 101;
            heapRefaz( &memP, 0 );
        } 
    }
}