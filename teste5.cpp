#include "leitura.h"
#include "similaridade.h"
#include "esparsa.h"
#include <stdio.h>

int main (int argc, char *argv[]) {
    ListaCompras lista;
    Matrizes matriz = {};
    MatrizCSR comprasCSR = {};
    MatrizCSR intersecaoCSR = {};

    if (leitura(argc,argv,lista) != 0) {
        printf("ERRO AO EXECUTAR O TESTE 5")
        return 1;
    }

    montarMatrizcompras(lista,matriz);

    if (matriz.compras == NULL){
        return 1;
    }

    matriz_multiplica_transposta(matriz);

    if(matriz.intersecao == NULL) {
        liberarMatrizes(matriz);
        return 1;
    }

    montarMatrizsimilaridade(matriz);

    if (matriz.similaridade == NULL){
        liberarMatrizes(matriz);
        return 1;
    }

    liberarMatrizes(matriz);
    

    return 0; 
}