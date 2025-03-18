#include "utilidades.h"

Estatisticas controle;

void limpaTerminal() {
    #ifdef _WIN32
        system("cls"); // Comando para limpar o terminal no Windows
    #else
        system("clear"); // Comando para limpar o terminal no Linux/Unix
    #endif
}

void inicializaControle(Estatisticas *controle){
    controle->numLeitura = 0;
    controle->numEscrita = 0;
    controle->numComparacoes = 0;
    controle->tempoInicio = 0;
    controle->tempoFinal = 0;
}

void imprimeControle(Estatisticas controle){
    printf("\033[1;33mNumero de Leituras:\033[0m %ld\n", controle.numLeitura);
    printf("\033[1;33mNumero de Escritas:\033[0m %ld\n", controle.numEscrita);
    printf("\033[1;33mNumero de Comparacoes:\033[0m %ld\n", controle.numComparacoes);
    printf("\033[1;33mTempo Total:\033[0m %ld\n", controle.tempoFinal - controle.tempoInicio);
}

void imprimeAluno(Aluno aluno){
    printf("%8ld %.2lf %2s %50s%30s\n", aluno.numinsc, aluno.nota, aluno.estado,
           aluno.cidade, aluno.curso);
}

int lerAlunoTXT(FILE *arquivo, Aluno *aluno){
    char c;
    if((c = fgetc(arquivo)) == '#')
        return 2;   //Fim do bloco atual
    
    controle.numLeitura ++;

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

bool verificaArgumentos(int argc, char *argv[]){
    // Verifica se o número de argumentos está correto
    if (argc < 4 || argc > 5) 
        return false;

    // Lê os argumentos da linha de comando
    int metodo = atoi(argv[1]);
    int quantidade = atoi(argv[2]);
    int situacao = atoi(argv[3]);

    // Verificação de erros no comando pesquisa
    if (metodo < 1 || metodo > 3){
        printf("\nMétodo inválido (1 a 3)\n");
        return false;
    }
    if (quantidade < 100 || quantidade > 471705){
        printf("\nQuantidade inválida (10 a 471.7050)\n");
        return false;
    }
    if (situacao < 1 || situacao > 3){
        printf("\nSituação inválida (1 a 3)\n");
        return false;
    }
    if (argc == 6 && strcmp(argv[5], "[-P]") != 0){
        printf("\nArgumento opcional inválido [-P]\n");
        return false;
    }

    return true;
} 

FILE* abreArquivo(int situacao, char *nomeArquivo){
    FILE *arquivo;

    switch (situacao){
        case 1:     // Crescente
            strcpy(nomeArquivo, "crescente.txt");
            break;
        case 2:     // Decrescente
            strcpy(nomeArquivo, "decrescente.txt");
            break;
        case 3:     // Aleatorio
            strcpy(nomeArquivo, "aleatorio.txt");
            break;
    }

    // Abre o arquivo correto para pesquisa
    arquivo = fopen(nomeArquivo, "r+b");
    if (arquivo == NULL){
        perror("Não foi possível abrir o arquivo de dados");
        return NULL;
    }

    return arquivo;
}

// Função para verificar se um arquivo está vazio
int arquivoVazio(FILE *arquivo) {
    fseek(arquivo, 0, SEEK_END);
    long tamanho = ftell(arquivo);
    fseek(arquivo, 0, SEEK_SET); // Retorna o ponteiro para o início do arquivo

    controle.numLeitura++;

    return tamanho == 0;
}

void reiniciaArquivos(FILE *fitasEntrada[], int tam) {
    for (int i = 0; i < tam; i++)
        rewind(fitasEntrada[i]);
}