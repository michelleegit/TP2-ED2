#include "qSort.h"

#define NOME_BIN "dados.bin"

// inicializar area
TipoArea inicializaArea(){
    TipoArea area;
    area.numCelOcupadas = 0;
    return area;
}

//algoritmo insertion para ordenacao interna
void insertionsort(TipoRegistro area[TAM_AREA], int numRegistros) {
    for (int i = 1; i < numRegistros; i++) {
        TipoRegistro temp = area[i];
        int j = i - 1;
        
        controle.numComparacoes++;
        while (j >= 0 && area[j].nota < temp.nota) { // ordena por nota
            controle.numComparacoes++;
            area[j + 1] = area[j];
            j--;
        }
        area[j + 1] = temp;
    }
}

void InsereItem(TipoRegistro UltLido, TipoArea *Area) {
    Area->tamArea[Area->numCelOcupadas] = UltLido;
    Area->numCelOcupadas++;
    insertionsort(Area->tamArea, Area->numCelOcupadas);
}

int ObterNumCelOcupadas(TipoArea *area){
    return area->numCelOcupadas;
}

void RetiraUltimo(TipoArea *area, TipoRegistro * R){
    *R = area->tamArea[area->numCelOcupadas-1];
    area->numCelOcupadas--;
}

void RetiraPrimeiro(TipoArea *area, TipoRegistro *R) {
    *R = area->tamArea[0];

    //deslocar elementos em uma posicao
    for (int i = 1; i < area->numCelOcupadas; i++) {
        area->tamArea[i - 1] = area->tamArea[i];
    }
    area->numCelOcupadas--;
}

void InserirArea(TipoArea *Area, TipoRegistro *UltLido, int *NRArea){
    InsereItem(*UltLido, Area);
    *NRArea = ObterNumCelOcupadas(Area);
}

void RetiraMax(TipoArea *Area, TipoRegistro *R, int *NRArea){
    RetiraUltimo(Area, R);
    *NRArea = ObterNumCelOcupadas(Area);
}

void RetiraMin(TipoArea *Area, TipoRegistro *R, int *NRArea){
    RetiraPrimeiro(Area, R);
    *NRArea = ObterNumCelOcupadas(Area);
}

void LeSup(FILE **ArqLEs, TipoRegistro *UltLido, int *Ls, short *OndeLer) {
    fseek(*ArqLEs, (*Ls - 1) * sizeof(TipoRegistro), SEEK_SET);
    fread(UltLido, sizeof(TipoRegistro), 1, *ArqLEs);
    controle.numLeitura += 2;

    (*Ls)--;
    *OndeLer = false;
}

void LeInf(FILE **ArqLi, TipoRegistro *UltLido, int *Li, short *OndeLer) {
    fread(UltLido, sizeof(TipoRegistro), 1, *ArqLi);
    controle.numLeitura++;

    (*Li)++;
    *OndeLer = true;
}

void EscreveMin(FILE **ArqEi, TipoRegistro R, int *Ei) {
    fwrite(&R, sizeof(TipoRegistro), 1, *ArqEi);
    controle.numEscrita++;

    (*Ei)++;
}

void EscreveMax(FILE **ArqLEs, TipoRegistro R, int *Es) {
    fseek(*ArqLEs, (*Es - 1) * sizeof(TipoRegistro), SEEK_SET);
    fwrite(&R, sizeof(TipoRegistro), 1, *ArqLEs);
    controle.numLeitura++;
    controle.numEscrita++;

    (*Es)--;
}

void Particao(FILE **ArqLi, FILE **ArqEi, FILE **ArqLEs, TipoArea Area, int Esq, int Dir, int *i, int *j) {
    int Ls = Dir, Es = Dir, Li = Esq, Ei = Esq, NRArea = 0;
    double Linf = INT_MIN, Lsup = INT_MAX;

    short OndeLer = true;
    TipoRegistro UltLido, R;

    fseek(*ArqLi, (Li - 1)* sizeof(TipoRegistro), SEEK_SET);
    fseek(*ArqEi, (Ei - 1)* sizeof(TipoRegistro), SEEK_SET);

    controle.numLeitura += 2;

    *i = Esq - 1;
    *j = Dir + 1;

    //se dados nao cabem na memoria princial, ocorre a particao
    while (Ls >= Li) {
        if (NRArea < TAM_AREA - 1) {
            if (OndeLer) {
                LeSup(ArqLEs, &UltLido, &Ls, &OndeLer);
            } else {
                LeInf(ArqLi, &UltLido, &Li, &OndeLer);
            }
            InserirArea(&Area, &UltLido, &NRArea);
            continue;
        }

        //interromper a alternancia caso a leitura e escrita inf e sup 
        //estejam na mesma posicao
        if (Ls == Es) {
            LeSup(ArqLEs, &UltLido, &Ls, &OndeLer);
        } else if (Li == Ei) {
            LeInf(ArqLi, &UltLido, &Li, &OndeLer);
        } else if (OndeLer) {
            LeSup(ArqLEs, &UltLido, &Ls, &OndeLer);
        } else {
            LeInf(ArqLi, &UltLido, &Li, &OndeLer);
        }

        //verifica se item lido é menor ou maior que os limites
        controle.numComparacoes++;
        if (UltLido.nota > Lsup) {
            *j = Es;
            EscreveMax(ArqLEs, UltLido, &Es);
            continue;
        }
        controle.numComparacoes++;
        if (UltLido.nota < Linf) {
            *i = Ei;
            EscreveMin(ArqEi, UltLido, &Ei);
            continue;
        }

        InserirArea(&Area, &UltLido, &NRArea);

        //remover maior ou menor registro para escrita
        if (Ei - Esq < Dir - Es) {
            RetiraMax(&Area, &R, &NRArea);
            EscreveMin(ArqEi, R, &Ei);
            Linf = R.nota;
        } else {
            RetiraMin(&Area, &R, &NRArea);
            EscreveMax(ArqLEs, R, &Es);
            Lsup = R.nota;
        }
    }

    //caso nao haja mais itens para serem inserido na memoria interna
    while (Ei <= Es) {
        RetiraMin(&Area, &R, &NRArea);
        EscreveMin(ArqEi, R, &Ei);
    }
}

void QuickSortExterno(FILE **ArqLi, FILE **ArqEi, FILE **ArqLEs, int Esq, int Dir) {
    int i, j;

    if (Dir - Esq < 1) 
        return;

    TipoArea Area = inicializaArea();

    Particao(ArqLi, ArqEi, ArqLEs, Area, Esq, Dir, &i, &j);

    fflush(*ArqLi);
    fflush(*ArqEi);
    fflush(*ArqLEs);

    if (i - Esq < Dir - j) {
        QuickSortExterno(ArqLi, ArqEi, ArqLEs, Esq, i);
        QuickSortExterno(ArqLi, ArqEi, ArqLEs, j, Dir);
    } else {
        QuickSortExterno(ArqLi, ArqEi, ArqLEs, j, Dir);
        QuickSortExterno(ArqLi, ArqEi, ArqLEs, Esq, i);
    }
}

void QSort(FILE *arqTxt, int quantidade) {
    FILE *arqBin;
    FILE *arqLi;
    FILE *arqEi;
    FILE *arqLEs;
    int cont = quantidade;

    // Criando um arquivo binário para armazenar os registros
    arqBin = fopen(NOME_BIN, "w+b");
    if (arqBin == NULL) {
        printf("\nERRO: Falha ao criar arquivo binário\n");
        return;
    }

    // Lendo registros do arquivo de texto e escrevendo no arquivo binário
    TipoRegistro reg;
    while (fscanf(arqTxt, "%ld %lf %s %50[^\n] %30[^\n]", &reg.numinsc, &reg.nota, reg.estado, reg.cidade, reg.curso) != EOF
            && cont > 0) {
        fwrite(&reg, sizeof(TipoRegistro), 1, arqBin);
        cont--;
    }
    fclose(arqBin);

    // Abrindo o arquivo binário para leitura e escrita
    arqLi = fopen(NOME_BIN, "r+b");
    arqEi = fopen(NOME_BIN, "r+b");
    arqLEs = fopen(NOME_BIN, "r+b");

    if (arqLi == NULL || arqEi == NULL || arqLEs == NULL) {
        printf("\nERRO: Falha ao abrir arquivo binário\n");
        return;
    }

    // Chamando a função de ordenação
    QuickSortExterno(&arqLi, &arqEi, &arqLEs, 1, quantidade);

    // Reabrindo o arquivo ordenado para exibição
    rewind(arqLi);
    arqTxt = fopen("dadosOrdenados.txt", "w");
    if (arqTxt == NULL) {
        printf("\nERRO: Falha ao criar arquivo de texto\n");
        fclose(arqLi);
        fclose(arqEi);
        fclose(arqLEs);
        return;
    }

    while (fread(&reg, sizeof(TipoRegistro), 1, arqLi))
        fprintf(arqTxt, "%8ld %.2lf %2s %50s%30s\n",
                reg.numinsc, reg.nota, reg.estado, reg.cidade, reg.curso);

    fclose(arqLi);
    fclose(arqEi);
    fclose(arqLEs);
    remove(NOME_BIN);
}