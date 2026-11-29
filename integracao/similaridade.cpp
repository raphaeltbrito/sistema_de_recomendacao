#include "similaridade.h"
#include <stdlib.h>
#include <stdio.h>
#include <ctime>
#include "recomendacao.h"

void liberarMatrizes(Matrizes &matriz) {
    for (int i = 0; i < matriz.nClientes; i++) {
        if (matriz.compras != NULL) {
            free(matriz.compras[i]);
        }

        if (matriz.intersecao != NULL) {
            free(matriz.intersecao[i]);
        }

        if (matriz.similaridade != NULL) {
            free(matriz.similaridade[i]);
        }
    }

    for (int i = 0; i < matriz.nProdutos; i++) {
        if (matriz.transposta != NULL) {
            free(matriz.transposta[i]);
        }
    }

    free(matriz.compras);
    free(matriz.transposta);
    free(matriz.intersecao);
    free(matriz.similaridade);

    matriz.compras = NULL;
    matriz.transposta = NULL;
    matriz.intersecao = NULL;
    matriz.similaridade = NULL;

    matriz.nClientes = 0;
    matriz.nProdutos = 0;
}

void montarMatrizcompras(const ListaCompras &lista, Matrizes &matriz) {
    liberarMatrizes(matriz);

    int nClientes = lista.cod_clientes.size();
    int nProdutos = lista.cod_produtos.size();

    if (nClientes == 0 || nProdutos == 0) {
        return;
    }

    matriz.nClientes = nClientes;
    matriz.nProdutos = nProdutos;

    matriz.compras = (int**) malloc(sizeof(int *) * nClientes);

    if (matriz.compras == NULL) {
        printf("Falha ao alocar a matriz das compras !!! ");
        matriz.nClientes = 0;
        matriz.nProdutos = 0;
        return;
    }

    for (int i = 0; i < nClientes; i++){
        matriz.compras[i] = NULL;
    }

    for (int i = 0; i < nClientes; i++){
        matriz.compras[i] = (int *) malloc (sizeof(int) * nProdutos);
        if (matriz.compras[i] == NULL){
            printf("Falha ao alocar a linha %d da matriz de compras!!", i);
            liberarMatrizes(matriz);
            return;
        }
    }

    for (int i = 0; i < nClientes; i++){
        for (int j = 0; j < nProdutos; j++){
            matriz.compras[i][j] = 0;
        }
    }

    for (int i = 0; i < nClientes; i++){
        for (int j = 0; j < lista.prod_clientes[i].size(); j++) {
            int indiceProduto = lista.prod_clientes[i][j];
            matriz.compras[i][indiceProduto] = 1;
        }
    }
}

void montarMatriztransposta(Matrizes &matriz) {
    if (matriz.nClientes == 0 || matriz.nProdutos == 0){
        return;
    }

    if (matriz.transposta != NULL){
        for (int i = 0; i < matriz.nProdutos; i++){
            free(matriz.transposta[i]);
        }

        free(matriz.transposta);
        matriz.transposta = NULL;
    }

    matriz.transposta = (int**) malloc(sizeof(int *) * matriz.nProdutos);

    if (matriz.transposta == NULL) {
        printf("Falha ao alocar a matriz transposta !!! ");
        liberarMatrizes(matriz);
        return;
    }

    for (int i = 0 ; i < matriz.nProdutos ; i++){
        matriz.transposta[i] = NULL;
    }

    for (int i = 0 ; i < matriz.nProdutos; i++) {
        matriz.transposta[i] = (int *) malloc (sizeof(int) * matriz.nClientes);
        if (matriz.transposta[i] == NULL){
                printf("Falha ao alocar a linha %d da matriz transposta!!", i);
                liberarMatrizes(matriz);
                return;
        }
    }

    for (int i = 0; i < matriz.nClientes; i++) {
        for (int j = 0; j < matriz.nProdutos; j++){
            matriz.transposta[j][i] = matriz.compras[i][j];
        }
    }
}

void montarMatrizintersecao(Matrizes &matriz) {
    if (matriz.nClientes == 0 || matriz.nProdutos == 0){
        return;
    }

    if (matriz.intersecao != NULL){
        for (int i = 0; i < matriz.nClientes; i++){
            free(matriz.intersecao[i]);
        }

        free(matriz.intersecao);
        matriz.intersecao = NULL;
    }
    
    matriz.intersecao = (int**) malloc(sizeof(int *) * matriz.nClientes);

    if (matriz.intersecao == NULL) {
        printf("Falha ao alocar a matriz intersecao !!! ");
        liberarMatrizes(matriz);
        return;
    }

    for (int i = 0; i < matriz.nClientes; i++){
        matriz.intersecao[i] = NULL;
    }
    for (int i = 0 ; i < matriz.nClientes; i++) {
        matriz.intersecao[i] = (int *) malloc (sizeof(int) * matriz.nClientes);
        if (matriz.intersecao[i] == NULL){
                printf("Falha ao alocar a linha %d da matriz intersecao!!", i);
                liberarMatrizes(matriz);
                return;
        }
    }

    for (int i = 0; i < matriz.nClientes; i++) {
        for (int j = 0; j < matriz.nClientes; j++) {
            matriz.intersecao[i][j] = 0;

            for (int k = 0; k < matriz.nProdutos; k++) {
                matriz.intersecao[i][j] +=
                    matriz.compras[i][k] *
                    matriz.transposta[k][j];
            }
        }
    }
}

void matriz_multiplica_transposta(Matrizes &matriz){
    if (matriz.nClientes == 0 || matriz.nProdutos == 0){
        return;
    }

    if (matriz.intersecao != NULL){
        for (int i = 0; i < matriz.nClientes; i++){
            free(matriz.intersecao[i]);
        }

        free(matriz.intersecao);
        matriz.intersecao = NULL;
    }
    
    matriz.intersecao = (int**) malloc(sizeof(int *) * matriz.nClientes);

    if (matriz.intersecao == NULL) {
        printf("Falha ao alocar a matriz intersecao !!! ");
        liberarMatrizes(matriz);
        return;
    }

    for (int i = 0; i < matriz.nClientes; i++){
        matriz.intersecao[i] = NULL;
    }
    for (int i = 0 ; i < matriz.nClientes; i++) {
        matriz.intersecao[i] = (int *) malloc (sizeof(int) * matriz.nClientes);
        if (matriz.intersecao[i] == NULL){
                printf("Falha ao alocar a linha %d da matriz intersecao!!", i);
                liberarMatrizes(matriz);
                return;
        }
    }

    matriz.nClientes;
    matriz.nProdutos;
    matriz.intersecao;

    for (int i = 0; i < matriz.nClientes; i++){
        for (int j = i; j <matriz.nClientes; j++){
            int produtos_em_comum = 0;
            for (int k = 0; k < matriz.nProdutos; k++){
                produtos_em_comum = produtos_em_comum + matriz.compras[i][k] * matriz.compras[j][k];
            }
            matriz.intersecao[i][j] = produtos_em_comum;
            matriz.intersecao[j][i] = produtos_em_comum;
        }
    }
}

void escolher_algoritmo (ListaCompras &lista, Matrizes &matriz, MatrizCSR &comprasCSR, MatrizCSR &intersecaoCSR){
    int opcao_algoritmo;
    printf("digite a opcao escolhida do algoritmo: (1 para A3 / 2 para A4 / 3 para A5): ");
    if (scanf("%d", &opcao_algoritmo) != 1) {
        return;
    }

    if (opcao_algoritmo == 1){
        montarMatrizcompras(lista, matriz);
        if (matriz.compras == NULL) return;
        montarMatriztransposta(matriz);
        if (matriz.transposta == NULL) return;
        montarMatrizintersecao(matriz);
        if (matriz.intersecao == NULL) return;
        montarMatrizsimilaridade(matriz);
    } else if (opcao_algoritmo == 2){
        montarMatrizcompras(lista, matriz);
        if (matriz.compras == NULL) return;
        matriz_multiplica_transposta(matriz);
        if (matriz.intersecao == NULL) return;
        montarMatrizsimilaridade(matriz);
    } else if (opcao_algoritmo == 3){
        montarComprasCSR(lista, comprasCSR);
        if (comprasCSR.row_ptr == NULL) return;
        montarIntersecaoCSR(comprasCSR, intersecaoCSR);
        if (intersecaoCSR.row_ptr == NULL) return;
    } else {
        printf("escolha de numero invalida\n");
        return;
    }

    if ((opcao_algoritmo == 1 || opcao_algoritmo == 2) && matriz.similaridade == NULL) {
        return;
    }

    for (int i = 0; i < 3; i++) {
        char codigo_cliente_input[20];
        printf("\nDigite o codigo do cliente %d de 3: ", i + 1);
        if (scanf("%19s", codigo_cliente_input) != 1) {
            return;
        }
        string cliente_alvo = codigo_cliente_input;

        if (lista.map_clientes.find(cliente_alvo) != lista.map_clientes.end()) {
            int indice_cliente = lista.map_clientes[cliente_alvo];

            ResultadoBusca resultado;
            if (opcao_algoritmo == 3) {
                resultado = buscarMaisSimilar(intersecaoCSR, indice_cliente);
            } else {
                resultado = buscarMaisSimilar(matriz, indice_cliente);
            }
            printf("\nCliente: %s\n", cliente_alvo.c_str());
            if (resultado.indiceCliente != -1) {
                printf("O cliente mais similar (indice): %d | Distancia: %.3f\n", resultado.indiceCliente, resultado.valor);
            } else {
                printf("Nenhum cliente com produtos em comum\n");
            }
            printf("====PRODUTOS COMPRADOS====\n");
            for (int p = 0; p < lista.prod_clientes[indice_cliente].size(); p++) {
                int produto = lista.prod_clientes[indice_cliente][p];
                printf("  Produto Comprado: %s\n", lista.nome_produtos[produto].c_str());
            }

            printf("====PRODUTOS RECOMENDADOS====\n");
            
            if (opcao_algoritmo == 1 || opcao_algoritmo == 2) {
                vector<ProdutoRanqueado> produtos_recomendados = RecomendarProdutos(lista, matriz, indice_cliente, 3);
                if (produtos_recomendados.size() == 0) {
                    printf("Nenhum produto disponivel para recomendacao\n");
                }

                for(int j = 0; j < produtos_recomendados.size(); j++){
                    int produto = produtos_recomendados[j].indice_produto_ranking;
                    string nome_recomendado = lista.nome_produtos[produto];
                    printf("Produto recomendado: %s\n", nome_recomendado.c_str());
                }
            } else if (opcao_algoritmo == 3){
                vector<ProdutoRanqueado> produtos_recomendados_CSR = RecomendarProdutos(comprasCSR, intersecaoCSR, indice_cliente, 3);
                if (produtos_recomendados_CSR.size() == 0){
                    printf("Nenhum produto disponivel para recomendacao\n");
                }

                for (int j = 0; j < produtos_recomendados_CSR.size(); j++) {
                    int produto = produtos_recomendados_CSR[j].indice_produto_ranking;
                    string nome_recomendado = lista.nome_produtos[produto];
                    printf("Produto recomendado: %s\n", nome_recomendado.c_str());
                }
            } 
        } else {
            printf("\nCliente %s nao encontrado.\n", cliente_alvo.c_str());
        }
    }
}

void montarMatrizsimilaridade(Matrizes &matriz) {
    if (matriz.nClientes == 0 || matriz.nProdutos == 0){
        return;
    }
    
    matriz.similaridade = (double**) malloc(sizeof(double *) * matriz.nClientes);

    if (matriz.similaridade == NULL) {
        printf("Falha ao alocar a matriz similaridade !!! ");
        liberarMatrizes(matriz);
        return;
    }

    for (int i = 0; i < matriz.nClientes; i++){
        matriz.similaridade[i] = NULL;
    }

    for (int i = 0 ; i < matriz.nClientes; i++) {
        matriz.similaridade[i] = (double *) malloc (sizeof(double) * matriz.nClientes);
        if (matriz.similaridade[i] == NULL){
                printf("Falha ao alocar a linha %d da matriz similaridade!!", i);
                liberarMatrizes(matriz);
                return;
        }
    }

    for (int i = 0; i < matriz.nClientes; i++) {
        for (int j = 0; j < matriz.nClientes; j++) {
            if (matriz.intersecao[i][i] == 0) {
                matriz.similaridade[i][j] = 1.0;
            } else {
                matriz.similaridade[i][j] = 1.0 - ((double) matriz.intersecao[i][j] / 
                matriz.intersecao[i][i]);
            }
        }
    }
}

void calcular_tempo(Matrizes &matriz){
    clock_t inicio_antigo = clock();
    montarMatriztransposta(matriz);
    montarMatrizintersecao(matriz);
    montarMatrizsimilaridade(matriz);
    clock_t fim_antigo = clock();
    double tempo_antigo = double(fim_antigo - inicio_antigo) / CLOCKS_PER_SEC;
    printf("\nTempo no algoritmo antigo (em segundos): %f", tempo_antigo);

    for (int i = 0; i < matriz.nClientes; i++) {
        if (matriz.similaridade != NULL) {
            free(matriz.similaridade[i]);
        }
    }
    free(matriz.similaridade);
    matriz.similaridade = NULL;


    clock_t inicio_novo = clock();
    matriz_multiplica_transposta(matriz);
    montarMatrizsimilaridade(matriz);
    clock_t fim_novo = clock();
    double tempo_novo = double(fim_novo - inicio_novo) / CLOCKS_PER_SEC;
    printf("\nTempo no algoritmo novo (em segundos): %f", tempo_novo);

    printf("\nDiferenca de tempo entre algoritmo antigo e algoritmo novo (em segundos): %f\n" , tempo_antigo - tempo_novo);
}

ResultadoBusca buscarMaisSimilar(const Matrizes &matriz, int clienteAlvo) {
    ResultadoBusca resultado;
    resultado.indiceCliente = -1;
    resultado.valor = 1.0;

    if (clienteAlvo < 0 || clienteAlvo >= matriz.nClientes) {
        return resultado;
    }

    if (matriz.similaridade == NULL) {
        return resultado;
    }

    for (int j = 0; j < matriz.nClientes; j++) {
        if (j == clienteAlvo) {
            continue;
        }

        double valorAtual = matriz.similaridade[clienteAlvo][j];

        if (valorAtual < resultado.valor) {
            resultado.indiceCliente = j;
            resultado.valor = valorAtual;
        }
    }

    return resultado;
}

double calcularDistanciaCSR(const MatrizCSR &intersecao, int i, int j) {
    double totalCliente = consultarValorCSR(intersecao, i, i);

    if (totalCliente == 0.0) {
        return 1.0;
    }

    double emComum = consultarValorCSR(intersecao, i, j);
    
    return 1.0 - emComum / totalCliente;
}

ResultadoBusca buscarMaisSimilar(const MatrizCSR &intersecao, int indice_cliente) {
    ResultadoBusca resultado;
    resultado.indiceCliente = -1;
    resultado.valor = 1.0;

    if (indice_cliente < 0 || indice_cliente >= intersecao.nLinhas) {
        return resultado;
    }

    if (intersecao.values == NULL) {
        return resultado;
    }

    for (int j = 0; j < intersecao.nLinhas; j++) {
        if (j == indice_cliente) {
            continue;
        }

        double valorAtual = calcularDistanciaCSR(intersecao, indice_cliente, j);

        if (valorAtual < resultado.valor) {
            resultado.indiceCliente = j;
            resultado.valor = valorAtual;
        }
    }

    return resultado;
}
