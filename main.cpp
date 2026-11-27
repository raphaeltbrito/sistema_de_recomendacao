#include "leitura.h"
#include "similaridade.h"
#include <iostream>
#include <stdio.h>
#include "recomendacao.h"
#include "esparsa.h"

int main(int argc, char *argv[]) {
    ListaCompras lista;
    MatrizCSR comprasCSR = {};
    MatrizCSR intersecaoCSR = {};
    

    if (leitura(argc, argv, lista) != 0) {
        printf("Erro ao ler o arquivo.\n");
        return 1;
    }


    montarComprasCSR(lista,comprasCSR);

    if (comprasCSR.row_ptr == NULL){
        return 1;
    }
    printf("\n=== COMPRAS CSR ===\n");

    printf("row_ptr: ");
    for (int i = 0; i <= comprasCSR.nLinhas; i++) {
        printf("%d ", comprasCSR.row_ptr[i]);
    }

    printf("\ncol_index: ");
    for (int i = 0; i < comprasCSR.qntElementosnaoNulos; i++) {
        printf("%d ", comprasCSR.col_index[i]);
    }

    printf("\nvalues: ");
    for (int i = 0; i < comprasCSR.qntElementosnaoNulos; i++) {
        printf("%.0f ", comprasCSR.values[i]);
    }
    printf("\n");

    montarIntersecaoCSR (comprasCSR, intersecaoCSR);
    //consultarValorCSR(intersecaoCSR, 0, 0);
    //consultarValorCSR(intersecaoCSR, 0, 1);
    //consultarValorCSR(intersecaoCSR, 0, 3);
    
    if (intersecaoCSR.row_ptr == NULL){
        LiberarCSR(comprasCSR);
        return 1;
    }

    printf("\n=== INTERSECAO CSR ===\n");
    printf("Linhas: %d\n", intersecaoCSR.nLinhas);
    printf("Elementos nao nulos: %d\n", intersecaoCSR.qntElementosnaoNulos);

    printf("\n=== COMPRAS CSR ===\n");
    printf("Linhas: %d\n", comprasCSR.nLinhas);
    printf("Elementos nao nulos: %d\n", comprasCSR.qntElementosnaoNulos);

    Matrizes matriz = {};
    int opcao_algoritmo;

    montarMatrizcompras(lista, matriz);

    calcular_tempo(matriz);
    
    printf("\ndigite a opcao do algoritmo (1 para algoritmo antigo e 2 para algoritmo novo): ");
    scanf("%d", &opcao_algoritmo);
    escolher_algoritmo(matriz, opcao_algoritmo);

    montarMatrizsimilaridade(matriz);

    if (matriz.similaridade == NULL){
        printf("Não foi possível construir as matrizes !!");
        liberarMatrizes(matriz);
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        char codigo_cliente_input[20];
        printf("\nDigite o codigo do cliente %d de 3: ", i + 1);
        scanf("%19s", codigo_cliente_input);
        string cliente_alvo = codigo_cliente_input;

        if (lista.map_clientes.find(cliente_alvo) != lista.map_clientes.end()) {
            int indice_cliente = lista.map_clientes[cliente_alvo];
            ResultadoBusca resultado = buscarMaisSimilar(intersecaoCSR, indice_cliente);
            printf("\nCliente: %s \nProdutos (nomes):\n", cliente_alvo.c_str());

            if (resultado.indiceCliente != -1){
                printf("O cliente mais similar (indice): %d | Distancia: %.3f\n", resultado.indiceCliente, resultado.valor);
            } else {
                printf ("Nao ha' outro cliente para comparar\n");
            }

            printf("====PRODUTOS COMPRADOS====\n");
            vector<int> produtos = lista.prod_clientes[indice_cliente];
            for (int id_prod : produtos) {
                string nome_externo = lista.nome_produtos[id_prod];
                printf("  Produto Comprado: %s\n", nome_externo.c_str());

            }

            printf("====PRODUTOS RECOMENDADOS====\n");
            vector<ProdutoRanqueado> recomendados = RecomendarProdutos(comprasCSR, intersecaoCSR, indice_cliente, 3);
            if (recomendados.size() == 0) {
                printf("Nenhum produto disponivel para recomendacao\n");
            }

            for(int j = 0; j < recomendados.size(); j++){
                int produto = recomendados[j].indice_produto_ranking;
                string nome_recomendado = lista.nome_produtos[produto];
                printf("Produto recomendado: %s\n", nome_recomendado.c_str());
            }
            
        } else {
            printf("\nCliente %s nao encontrado.\n", cliente_alvo.c_str());
        }

    }
    
    liberarMatrizes(matriz);
    LiberarCSR(comprasCSR);
    LiberarCSR(intersecaoCSR);

    return 0;
}