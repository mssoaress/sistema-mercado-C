#include <stdio.h>
#include "estoque.h"
#include "produtos.h"
#include "fornecedores.h"
#include "entrada.h"

static ItemEstoque itens[MAX_ITENS_ESTOQUE];
static int totalItens = 0;

static int indiceItem(int produtoId)
{
    for (int i = 0; i < totalItens; i++)
        if (itens[i].ativo && itens[i].produtoId == produtoId)
            return i;
    return -1;
}

static int obterOuCriarItem(int produtoId)
{
    int idx = indiceItem(produtoId);
    if (idx != -1)
        return idx;

    if (totalItens >= MAX_ITENS_ESTOQUE)
        return -1;

    itens[totalItens].produtoId = produtoId;
    itens[totalItens].quantidade = 0;
    itens[totalItens].minimo = 0;
    itens[totalItens].ativo = 1;
    return totalItens++;
}

int estoqueQuantidade(int produtoId)
{
    int idx = indiceItem(produtoId);
    return idx == -1 ? 0 : itens[idx].quantidade;
}

int estoqueAdicionar(int produtoId, int quantidade)
{
    if (quantidade <= 0 || buscarProdutoPorId(produtoId) == -1)
        return -1;

    int idx = obterOuCriarItem(produtoId);
    if (idx == -1)
        return -1;

    itens[idx].quantidade += quantidade;
    return 0;
}

int estoqueBaixar(int produtoId, int quantidade)
{
    int idx = indiceItem(produtoId);
    if (idx == -1 || quantidade <= 0 || itens[idx].quantidade < quantidade)
        return -1;

    itens[idx].quantidade -= quantidade;
    return 0;
}

void registrarEntradaEstoque(void)
{
    int produtoId = lerInteiro("ID do produto: ");
    if (buscarProdutoPorId(produtoId) == -1)
    {
        printf("Produto nao encontrado.\n");
        return;
    }

    int qtd = lerInteiro("Quantidade recebida: ");
    if (qtd <= 0)
    {
        printf("Quantidade invalida.\n");
        return;
    }

    int fornecedorId = lerInteiro("ID do fornecedor (0 para nao informar): ");
    if (fornecedorId != 0 && buscarFornecedorPorId(fornecedorId) == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }

    if (estoqueAdicionar(produtoId, qtd) == 0)
        printf("Entrada registrada. Estoque atual: %d\n", estoqueQuantidade(produtoId));
    else
        printf("Nao foi possivel registrar a entrada (estoque cheio?).\n");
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
    int qtd = lerInteiro("Quantidade a retirar (perda/ajuste): ");

    if (estoqueBaixar(produtoId, qtd) == 0)
        printf("Saida registrada. Estoque atual: %d\n", estoqueQuantidade(produtoId));
    else
        printf("Quantidade invalida ou estoque insuficiente.\n");
}

void listarEstoque(void)
{
    int encontrados = 0;

    printf("\n%-12s %-12s %-10s\n", "ID Produto", "Quantidade", "Minimo");
    for (int i = 0; i < totalItens; i++)
    {
        if (!itens[i].ativo)
            continue;
        printf("%-12d %-12d %-10d%s\n", itens[i].produtoId, itens[i].quantidade,
               itens[i].minimo, itens[i].quantidade <= itens[i].minimo ? "  <-- BAIXO" : "");
        encontrados++;
    }
    if (!encontrados)
        printf("Estoque vazio.\n");
}

void listarEstoqueBaixo(void)
{
    int encontrados = 0;

    printf("\n--- Produtos com estoque baixo ---\n");
    for (int i = 0; i < totalItens; i++)
    {
        if (itens[i].ativo && itens[i].quantidade <= itens[i].minimo)
        {
            printf("Produto %d: %d un. (minimo %d)\n",
                   itens[i].produtoId, itens[i].quantidade, itens[i].minimo);
            encontrados++;
        }
    }
    if (!encontrados)
        printf("Nenhum produto abaixo do minimo.\n");
}

void menuEstoque(void)
{
    int opcao;

    do
    {
        printf("\n----- ESTOQUE -----\n");
        printf("1 - Registrar entrada (compra de fornecedor)\n");
        printf("2 - Registrar saida (perda/ajuste)\n");
        printf("3 - Consultar produto\n");
        printf("4 - Listar estoque\n");
        printf("5 - Definir estoque minimo\n");
        printf("6 - Alertas de estoque baixo\n");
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
                printf("Produto %d: %d unidade(s) em estoque.\n", id, estoqueQuantidade(id));
            break;
        }
        case 4:
            listarEstoque();
            break;
        case 5:
        {
            int id = lerInteiro("ID do produto: ");
            if (buscarProdutoPorId(id) == -1)
            {
                printf("Produto nao encontrado.\n");
                break;
            }
            int minimo = lerInteiro("Novo estoque minimo: ");
            if (minimo < 0)
            {
                printf("Valor invalido.\n");
                break;
            }
            int idx = obterOuCriarItem(id);
            if (idx == -1)
                printf("Estoque cheio.\n");
            else
            {
                itens[idx].minimo = minimo;
                printf("Estoque minimo atualizado.\n");
            }
            break;
        }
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