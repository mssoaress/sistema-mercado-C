# Documentacao

O sistema e dividido em modulos, cada um com seu .c e .h:

- main.c: menu principal, menu de produtos e de funcionarios
- entrada.c: funcoes de leitura do teclado (texto, inteiro e valor), pra nao travar quando digita letra no lugar de numero
- produtos.c: cadastro de produtos
- funcionarios.c: cadastro de funcionarios
- fornecedores.c: cadastro de fornecedores
- estoque.c: entrada e saida de produtos, estoque minimo
- vendas.c: vendas, cancelamento e relatorio

Os dados ficam guardados em vetores, entao quando fecha o programa perde tudo.

## Ordem pra testar

1. cadastra um fornecedor
2. cadastra um produto (pode por 0 no fornecedor se nao tiver)
3. cadastra um funcionario
4. no estoque, da entrada no produto
5. faz a venda

## Observacoes

- o ID e gerado sozinho
- nao deixa vender mais do que tem no estoque
- o preco da venda e o preco que ta no cadastro do produto
- quando cancela uma venda os produtos voltam pro estoque
- so da pra remover produto com estoque zerado
- nao da pra cancelar venda de produto que ja foi removido
- so da pra remover fornecedor que nao tem produto ligado nele
- o preco pode ser digitado com virgula ou ponto
