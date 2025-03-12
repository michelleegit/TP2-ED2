#include "substituicao.h"
#include "heap.h"


int lerAluno(FILE *arquivo, Aluno *aluno) {
    char c;
    if( (c = fgetc(arquivo)) == '#'){

        return 2;//fim do bloco atual
    }
    ungetc(c, arquivo);
    // Extrai os dados corretamente com fscanf (ou sscanf)
    if(fscanf( arquivo, "%8ld %lf %2s %50[^\n] %30[^\n]", 
           &aluno->numinsc, 
           &aluno->nota, 
           aluno->estado, 
           aluno->cidade, 
           aluno->curso ) != EOF)

        return 1;  // Leitura bem-sucedida
    else    
        return 0;  // Fim do arquivo
}

void selecaoPorSub(FILE *arquivo, Heap memP, FILE *fitasEntrada[FITA]){
    
    Aluno alunoTemp;
    double notaInserida = -1; 
    int i = 0;

    //ler 10 alunos e inserir no heap
    for(int i = 0; i < MAX_TAM; i++) {
        if(lerAluno(arquivo, &alunoTemp))
            inserirHeap(&memP, alunoTemp);
    }


    //enquanto não for raiz
    while ( memP.tamanho != 0 ) {

        if ( memP.dados[0].nota > 100 ) {
            for( int j = 0; j < MAX_TAM; j++ ){
                memP.dados[j].nota -= 101;
            }
            notaInserida = -1;
            
            //alternar as 10 fitas, ao chegar na última fita garante que volta pra 0, caso tenha mais notas a serem lidas
            fitaAtual = (fitaAtual + 1) % NUM_FITAS; 
            fprintf(fitasSaida[fitaAtual], "#\n");// Marca fim do bloco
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
        
        // Marca a nota menor que a última inserida
        else {
            memP.dados[0].nota += 101;
            heapRefaz( &memP, 0 );
        } 
    }
}
