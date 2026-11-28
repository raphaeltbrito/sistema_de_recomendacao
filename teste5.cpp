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
        printf("ERRO AO EXECUTAR O TESTE 5\n");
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

    montarComprasCSR(lista,comprasCSR);

    if (comprasCSR.row_ptr == NULL) {
        liberarMatrizes(matriz);
        return 1;
    }

    montarIntersecaoCSR(comprasCSR, intersecaoCSR);

    if(intersecaoCSR.row_ptr == NULL) {
        LiberarCSR(comprasCSR);
        liberarMatrizes(matriz);
        return 1;
    }

    int divergencias = 0;
    for (int i = 0; i < matriz.nClientes; i++) {
        for (int j = 0; j < matriz.nClientes; j++) {
            double distanciaDensa = matriz.similaridade[i][j];
            double distanciaCSR = calcularDistanciaCSR(intersecaoCSR,i,j);
            double diferenca = distanciaDensa - distanciaCSR;
            if (diferenca < 0.0) {
                diferenca = -diferenca;
            }
            if (diferenca > 0.000000001) {
                divergencias++;
            }
        }
    }
    printf("Divergencias nas distancias: %d\n", divergencias);

    size_t n = matriz.nClientes;
    size_t m = matriz.nProdutos;
    size_t memoriaDensa = n * sizeof(int *) + n * m * sizeof(int) + n * sizeof(int *) + n * n * sizeof(int) + n * sizeof(double *) + n * n * sizeof(double);

    size_t QntnaoNulosdeCompras = comprasCSR.qntElementosnaoNulos;
    size_t QntnaoNulosdeIntersecao = intersecaoCSR.qntElementosnaoNulos;
    size_t memoriaCSR = QntnaoNulosdeCompras * sizeof(double) + QntnaoNulosdeCompras * sizeof(int) + (n + 1) * sizeof(int) + QntnaoNulosdeIntersecao * sizeof(double) + QntnaoNulosdeIntersecao * sizeof(int) + (n + 1) * sizeof(int);

    printf ("Memoria Densa : %zu bytes\n", memoriaDensa);
    printf ("Memoria CSR : %zu bytes\n", memoriaCSR);
    if (memoriaDensa > 0) {
        double economia = 100.0 * (1.0 - (double) memoriaCSR / (double) memoriaDensa);
        printf("Economia foi de: %.2f%%\n", economia);
    }


    LiberarCSR(intersecaoCSR);
    LiberarCSR(comprasCSR);
    liberarMatrizes(matriz);


    return 0;
}