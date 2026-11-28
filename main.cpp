#include "leitura.h"
#include "similaridade.h"
#include <stdio.h>
#include "esparsa.h"

int main(int argc, char *argv[]) {
    ListaCompras lista;
    Matrizes matriz = {};
    MatrizCSR comprasCSR = {};
    MatrizCSR intersecaoCSR = {};

    if (leitura(argc, argv, lista) != 0) {
        printf("Erro ao ler o arquivo.\n");
        return 1;
    }

    escolher_algoritmo(lista, matriz, comprasCSR, intersecaoCSR);

    liberarMatrizes(matriz);
    LiberarCSR(comprasCSR);
    LiberarCSR(intersecaoCSR);
    return 0;
}