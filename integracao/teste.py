import meu_solver

cod_clientes = ["A", "B", "C"]
cod_produtos = [100, 200, 300, 400]
compras = [[0, 1], [1, 2], [3]]

for opcao in range(1,4):
    print("opcao", opcao)
    print("  similaridade:", meu_solver.similaridade(
        cod_clientes=cod_clientes,
        cod_produtos=cod_produtos,
        compras=compras,
        cliente_alvo=0,
        opcao=opcao))
    print("  recomendacao:", meu_solver.recomendacao(
        cod_clientes=cod_clientes,
        cod_produtos=cod_produtos,
        compras=compras,
        cliente_alvo=0,
        k=2,
        opcao=opcao))