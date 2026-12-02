#include <stdio.h>
#include "estoque.h"
#include "produtos.h"
#include "fornecedores.h"
#include "entrada.h"

static ItemEstoque itens[MAX_ITENS_ESTOQUE];
static int totalItens = 0;

static int buscarItem(int produtoId)
{
    for (int i = 0; i < totalItens; i++)
    {
        if (itens[i].produtoId == produtoId)
            return i;
    }
    return -1;
}

/* produto que nunca entrou no estoque ainda nao tem item, entao cria um zerado */
static int buscarOuCriarItem(int produtoId)
{
    int pos = buscarItem(produtoId);
    if (pos != -1)
        return pos;

    if (totalItens >= MAX_ITENS_ESTOQUE)
        return -1;

    itens[totalItens].produtoId = produtoId;
    itens[totalItens].quantidade = 0;
    itens[totalItens].minimo = 0;
    totalItens++;

    return totalItens - 1;
}

int estoqueQuantidade(int produtoId)
{
    int pos = buscarItem(produtoId);
    if (pos == -1)
        return 0;
    return itens[pos].quantidade;
}

/* retorna 0 se deu certo e -1 se nao deu */
int estoqueAdicionar(int produtoId, int quantidade)
{
    if (quantidade <= 0 || buscarProdutoPorId(produtoId) == -1)
        return -1;

    int pos = buscarOuCriarItem(produtoId);
    if (pos == -1)
        return -1;

    itens[pos].quantidade += quantidade;
    return 0;
}

int estoqueBaixar(int produtoId, int quantidade)
{
    int pos = buscarItem(produtoId);
    if (pos == -1 || quantidade <= 0 || itens[pos].quantidade < quantidade)
        return -1;

    itens[pos].quantidade -= quantidade;
    return 0;
}

/* chamado quando o produto e removido, pra nao ficar item sobrando no estoque */
void estoqueRemoverProduto(int produtoId)
{
    int pos = buscarItem(produtoId);
    if (pos == -1)
        return;

    for (int i = pos; i < totalItens - 1; i++)
    {
        itens[i] = itens[i + 1];
    }
    totalItens--;
}

void registrarEntradaEstoque(void)
{
    int produtoId = lerInteiro("ID do produto: ");
    if (buscarProdutoPorId(produtoId) == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    int quantidade = lerInteiroPositivo("Quantidade recebida: ");

    int fornecedorId = lerInteiro("ID do fornecedor (0 se nao quiser informar): ");
    if (fornecedorId != 0 && buscarFornecedorPorId(fornecedorId) == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }

    if (estoqueAdicionar(produtoId, quantidade) == 0)
        printf("Entrada registrada. Estoque atual: %d\n", estoqueQuantidade(produtoId));
    else
        printf("Nao deu pra registrar a entrada, o estoque esta cheio.\n");
}

void registrarSaidaEstoque(void)
{
    int produtoId = lerInteiro("ID do produto: ");
    if (buscarProdutoPorId(produtoId) == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("Estoque atual: %d\n", estoqueQuantidade(produtoId));
    int quantidade = lerInteiroPositivo("Quantidade que vai sair (perda/ajuste): ");

    if (estoqueBaixar(produtoId, quantidade) == 0)
        printf("Saida registrada. Estoque atual: %d\n", estoqueQuantidade(produtoId));
    else
        printf("Estoque insuficiente.\n");
}

void definirEstoqueMinimo(void)
{
    int produtoId = lerInteiro("ID do produto: ");
    if (buscarProdutoPorId(produtoId) == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    int minimo = lerInteiro("Novo estoque minimo: ");
    while (minimo < 0)
    {
        printf("O minimo nao pode ser negativo.\n");
        minimo = lerInteiro("Novo estoque minimo: ");
    }

    int pos = buscarOuCriarItem(produtoId);
    if (pos == -1)
    {
        printf("Estoque cheio.\n");
        return;
    }

    itens[pos].minimo = minimo;
    printf("Estoque minimo atualizado.\n");
}

void listarEstoque(void)
{
    if (totalItens == 0)
    {
        printf("Estoque vazio.\n");
        return;
    }

    printf("\n%-12s %-12s %-10s\n", "ID Produto", "Quantidade", "Minimo");
    for (int i = 0; i < totalItens; i++)
    {
        printf("%-12d %-12d %-10d", itens[i].produtoId, itens[i].quantidade, itens[i].minimo);
        if (itens[i].quantidade <= itens[i].minimo)
            printf(" (baixo)");
        printf("\n");
    }
}

void listarEstoqueBaixo(void)
{
    int achou = 0;

    printf("\nProdutos com estoque baixo:\n");
    for (int i = 0; i < totalItens; i++)
    {
        if (itens[i].quantidade <= itens[i].minimo)
        {
            printf("Produto %d: %d unidade(s), minimo %d\n",
                   itens[i].produtoId, itens[i].quantidade, itens[i].minimo);
            achou = 1;
        }
    }

    if (!achou)
        printf("Nenhum produto abaixo do minimo.\n");
}

void menuEstoque(void)
{
    int opcao;

    do
    {
        printf("\n----- ESTOQUE -----\n");
        printf("1 - Registrar entrada\n");
        printf("2 - Registrar saida\n");
        printf("3 - Consultar produto\n");
        printf("4 - Listar estoque\n");
        printf("5 - Definir estoque minimo\n");
        printf("6 - Ver estoque baixo\n");
        printf("0 - Voltar\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            registrarEntradaEstoque();
            break;
        case 2:
            registrarSaidaEstoque();
            break;
        case 3:
        {
            int id = lerInteiro("ID do produto: ");
            if (buscarProdutoPorId(id) == -1)
                printf("Produto nao encontrado.\n");
            else
                printf("Produto %d tem %d unidade(s) em estoque.\n", id, estoqueQuantidade(id));
            break;
        }
        case 4:
            listarEstoque();
            break;
        case 5:
            definirEstoqueMinimo();
            break;
        case 6:
            listarEstoqueBaixo();
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}
