#include "substituicao.h"
#include "heap.h"


int lerAluno(FILE *arquivo, Aluno *aluno) {
    char c;
    if( (c = fgetc(arquivo)) == '#'){
        return 2;//fim do bloco atual
    }
    ungetc(c, arquivo);
    // Extrai os dados corretamente com fscanf (ou sscanf)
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

    //ler 19 alunos e inserir no heap
    for(int i = 0; i < TAM; i++) {
        if(lerAluno(arquivo, &alunoTemp))
            inserirHeap(&memP, alunoTemp);
    }


    while ( memP.tamanho != 0 ) {
        if ( memP.dados[0].nota > 100 ) {
            for( int j = 0; j < TAM; j++ ){
                memP.dados[j].nota -= 101;
            }
            notaInserida = -1;
            if(i < TAM - 1)
                i++;
            else{
                i = 0;
                for(int k = 0; k < TAM; k++){
                    fprintf(fitasEntrada[k], "#");
                }
            }
        }
        
        // Checa se a nota atual é maior que a inserida anteriormente
        if (memP.dados[0].nota >= notaInserida) {
            // Retirar o aluno com menor nota e inserir no bloco
            alunoTemp = removerHeap( &memP );
            fprintf( fitasEntrada[i], "%8ld %.2lf %2s %50s%30s\n", alunoTemp.numinsc, alunoTemp.nota, alunoTemp.estado, alunoTemp.cidade, alunoTemp.curso );

            notaInserida = alunoTemp.nota;

            if(lerAluno(arquivo, &alunoTemp)){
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