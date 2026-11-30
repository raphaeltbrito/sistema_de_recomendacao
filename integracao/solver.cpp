#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

#include "similaridade.h"
#include "recomendacao.h"
#include <vector>
#include <tuple>

tuple<int, double> similaridade(
    const vector<string>& cod_clientes, 
    const vector<int>& cod_produtos, 
    const vector<vector<int>>& compras, 
    int cliente_alvo, 
    int opcao){
        ListaCompras lista;
        Matrizes matriz = {};
        MatrizCSR comprasCSR = {};
        MatrizCSR intersecaoCSR = {};

        lista.cod_clientes = cod_clientes;
        lista.cod_produtos = cod_produtos;
        lista.prod_clientes = compras;

        ResultadoBusca r;
        r.indiceCliente = -1.0;
        r.valor = 1.0;

        if (opcao == 1){
            montarMatrizcompras(lista, matriz);
            montarMatriztransposta(matriz);
            montarMatrizintersecao(matriz);
            montarMatrizsimilaridade(matriz);
            r = buscarMaisSimilar(matriz, cliente_alvo);
        } else if (opcao == 2){
            montarMatrizcompras(lista, matriz);
            matriz_multiplica_transposta(matriz);
            montarMatrizsimilaridade(matriz);
            r = buscarMaisSimilar(matriz, cliente_alvo);
        } else if (opcao == 3){
            montarComprasCSR(lista, comprasCSR);
            montarIntersecaoCSR(comprasCSR, intersecaoCSR);
            r = buscarMaisSimilar(intersecaoCSR, cliente_alvo);
        }

        liberarMatrizes(matriz);
        LiberarCSR(comprasCSR);
        LiberarCSR(intersecaoCSR);

        return make_tuple(r.indiceCliente, r.valor);
    }

vector<int> recomendacao(
    const vector<string>& cod_clientes, 
    const vector<int>& cod_produtos, 
    const vector<vector<int>>& compras, 
    int cliente_alvo, 
    int numeroRecomendacoes, 
    int opcao){

        ListaCompras lista;
        Matrizes matriz = {};
        MatrizCSR comprasCSR = {};
        MatrizCSR intersecaoCSR = {};

        lista.cod_clientes = cod_clientes;
        lista.cod_produtos = cod_produtos;
        lista.prod_clientes = compras;

        vector<ProdutoRanqueado> recomendados;

        if (opcao == 1){
            montarMatrizcompras(lista, matriz);
            montarMatriztransposta(matriz);
            montarMatrizintersecao(matriz);
            montarMatrizsimilaridade(matriz);
            recomendados = RecomendarProdutos(lista, matriz, cliente_alvo, numeroRecomendacoes);
        } else if (opcao == 2){
            montarMatrizcompras(lista, matriz);
            matriz_multiplica_transposta(matriz);
            montarMatrizsimilaridade(matriz);
            recomendados = RecomendarProdutos(lista, matriz, cliente_alvo, numeroRecomendacoes);
        } else if (opcao == 3){
            montarComprasCSR(lista, comprasCSR);
            montarIntersecaoCSR(comprasCSR, intersecaoCSR);
            recomendados = RecomendarProdutos(comprasCSR, intersecaoCSR, cliente_alvo, numeroRecomendacoes);
        }

        vector<int> resultado; 
        for (int i = 0; i < recomendados.size(); i++){
            resultado.push_back(recomendados[i].indice_produto_ranking);
        }

        liberarMatrizes(matriz);
        LiberarCSR(comprasCSR);
        LiberarCSR(intersecaoCSR);

        return resultado;
}

void comparar_tempos (const vector<string>& cod_clientes, 
    const vector<int>& cod_produtos, 
    const vector<vector<int>>& compras) {
        ListaCompras lista;
        Matrizes matriz = {};
        lista.cod_clientes = cod_clientes;
        lista.cod_produtos = cod_produtos;
        lista.prod_clientes = compras;
        montarMatrizcompras(lista,matriz);
        calcular_tempo(matriz);
        liberarMatrizes(matriz);
    }
    
PYBIND11_MODULE(meu_solver, m){
    m.doc() = "Integracao Python-C++ do Sistema de Recomendacao";

    m.def ("comparar_tempos", &comparar_tempos,
        "Compara os tempos dos algoritmos",
        py::arg("cod_clientes"),
        py::arg("cod_produtos"),
        py::arg("compras"));

    m.def("similaridade", &similaridade,
          "Retorna (indice do cliente mais similar, distancia)",
          py::arg("cod_clientes"),
          py::arg("cod_produtos"),
          py::arg("compras"),
          py::arg("cliente_alvo"),
          py::arg("opcao"));

    m.def("recomendacao", &recomendacao,
          "Retorna os k produtos recomendados",
          py::arg("cod_clientes"),
          py::arg("cod_produtos"),
          py::arg("compras"),
          py::arg("cliente_alvo"),
          py::arg("k"),
          py::arg("opcao"));
}
