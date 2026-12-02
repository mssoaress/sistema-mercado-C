#include <stdio.h>
#include "produtos.h"
#include "fornecedores.h"
#include "estoque.h"
#include "entrada.h"

static Produto produtos[MAX_PRODUTOS];
static int totalProdutos = 0;
static int proximoId = 1;

static void lerDadosProduto(Produto *p)
{
    lerTextoObrigatorio("Nome: ", p->nome, TAM_NOME);
    p->preco = lerValorPositivo("Preco: ");
    p->idFornecedor = lerInteiro("ID do fornecedor (0 se nao tiver): ");
    while (p->idFornecedor != 0 && buscarFornecedorPorId(p->idFornecedor) == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        p->idFornecedor = lerInteiro("ID do fornecedor (0 se nao tiver): ");
    }

    printf("Categoria: ");
    lerTexto(p->categoria, TAM_CATEGORIA);
}

void cadastrarProduto(void)
{
    if (totalProdutos >= MAX_PRODUTOS)
    {
        printf("Limite de produtos atingido.\n");
        return;
    }

    Produto novo;
    lerDadosProduto(&novo);
    novo.id = proximoId++;

    produtos[totalProdutos] = novo;
    totalProdutos++;

    printf("Produto cadastrado com ID %d.\n", novo.id);
}

void listarProdutos(void)
{
    if (totalProdutos == 0)
    {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    printf("\n%-4s %-30s %10s %-12s %s\n", "ID", "Nome", "Preco", "Fornecedor", "Categoria");
    for (int i = 0; i < totalProdutos; i++)
    {
        printf("%-4d %-30s %10.2f %-12d %s\n",
               produtos[i].id,
               produtos[i].nome,
               produtos[i].preco,
               produtos[i].idFornecedor,
               produtos[i].categoria);
    }
}

/* retorna a posicao do produto no vetor, ou -1 se nao existir */
int buscarProdutoPorId(int id)
{
    for (int i = 0; i < totalProdutos; i++)
    {
        if (produtos[i].id == id)
            return i;
    }
    return -1;
}

/* retorna 1 se algum produto usa esse fornecedor */
int fornecedorTemProdutos(int idFornecedor)
{
    for (int i = 0; i < totalProdutos; i++)
    {
        if (produtos[i].idFornecedor == idFornecedor)
            return 1;
    }
    return 0;
}

float precoDoProduto(int id)
{
    int pos = buscarProdutoPorId(id);
    if (pos == -1)
        return 0;
    return produtos[pos].preco;
}

void editarProduto(int id)
{
    int pos = buscarProdutoPorId(id);
    if (pos == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("Editando produto %d (%s)\n", produtos[pos].id, produtos[pos].nome);
    lerDadosProduto(&produtos[pos]);
    printf("Produto atualizado.\n");
}

void removerProduto(int id)
{
    int pos = buscarProdutoPorId(id);
    if (pos == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    if (estoqueQuantidade(id) > 0)
    {
        printf("Nao da pra remover, o produto ainda tem estoque.\n");
        return;
    }

    for (int i = pos; i < totalProdutos - 1; i++)
    {
        produtos[i] = produtos[i + 1];
    }
    totalProdutos--;
    estoqueRemoverProduto(id);

    printf("Produto removido.\n");
}
