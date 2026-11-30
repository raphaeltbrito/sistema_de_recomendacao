import csv

def ler_arquivo_csv(caminho):   
    cod_clientes = []
    map_clientes = {}

    cod_produtos = []
    map_produtos = {}

    nome_produtos = []
    compras = []

    with open(caminho,"r",encoding="utf-8",newline="") as arquivo:
        leitor = csv.reader(arquivo)
        next(leitor,None)
        for linha in leitor:

            if len(linha) < 4:
                continue

            cliente = linha[1]
            produto = int(linha[2])
            nome = linha[3]

            if cliente not in map_clientes:
                 map_clientes[cliente] = len(cod_clientes)
                 cod_clientes.append(cliente)
                 compras.append([])

            if produto not in map_produtos:
                map_produtos[produto] = len(cod_produtos)
                cod_produtos.append(produto)
                nome_produtos.append(nome)
            
            indice_cliente = map_clientes[cliente]
            indice_produto = map_produtos[produto]
            compras[indice_cliente].append(indice_produto)
            

    return cod_clientes, map_clientes, cod_produtos, map_produtos, nome_produtos, compras


print(ler_arquivo_csv("../dados/teste_recomendacao.csv"))