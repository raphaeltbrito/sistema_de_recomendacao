from leitura import ler_arquivo_csv
import meu_solver



dados = ler_arquivo_csv("../dados_venda_cluster_6.csv")

cod_clientes,map_clientes,cod_produtos,map_produtos,nome_produtos,compras = dados

print(f"Clientes: {len(cod_clientes)}")
print(f"Produtos: {len(cod_produtos)}")

print(cod_clientes[0])
print(cod_clientes[1])
print(cod_clientes[2])


meu_solver.comparar_tempos(cod_clientes,cod_produtos,compras)
print()

opcao = 0
while 1 > opcao or opcao > 3:
    try:
        opcao = int(input("[1] Algoritmo denso original\n[2] Algoritmo denso otimizado\n[3] Algoritmo com CSR\n\nEscolha um algoritmo: "))
    except ValueError:
        opcao = 0

    if opcao < 1 or opcao > 3:
        print("Opcao Invalida tente novamente!\n")

for consulta in range (3):
    cliente_alvo = input("\nDigite o codigo do cliente: ")

    if cliente_alvo in map_clientes:
        indice_cliente = map_clientes[cliente_alvo]
        indice_similar,distancia = meu_solver.similaridade(cod_clientes,cod_produtos,compras,indice_cliente,opcao)

        if indice_similar != -1 :
            print(f"\n Cliente mais similar: {cod_clientes[indice_similar]}")
            print(f"Distancia: {distancia}")
        else:
            print("Nenhum cliente com produtos em comum")

        print(f"\n====== PRODUTOS DO CLIENTE {cliente_alvo} ======")
        for indice_produto in compras[indice_cliente]:
            print(nome_produtos[indice_produto])

        recomendados = meu_solver.recomendacao(cod_clientes,cod_produtos,compras,indice_cliente,2,opcao)
        print(f"\n====== PRODUTOS RECOMENDADOS PARA {cliente_alvo} ======")
        if recomendados:
            for indice_produto in recomendados:
                print(nome_produtos[indice_produto])
        else:
            print("Nenhum produto disponivel para recomendacao")
    else:
        print("Cliente nao encontrado")


