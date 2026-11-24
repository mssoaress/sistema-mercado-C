#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produtos.h"

static Produto produtos[MAX_PRODUTOS];
static int totalProdutos = 0;
static int proximoId = 1;

void lerTexto(char *destino, int tamanho)
{
    if (fgets(destino, tamanho, stdin) == NULL)
    {
        printf("\nEntrada encerrada.\n");
        exit(0);
    }

    size_t fim = strcspn(destino, "\n");
    if (destino[fim] == '\n')
    {
        destino[fim] = '\0';
    }
    else
    {
        /* texto maior que o campo: descarta o resto da linha */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

int lerInteiro(const char *mensagem)
{
    char linha[32];
    int valor;

    while (1)
    {
        printf("%s", mensagem);
        lerTexto(linha, sizeof(linha));
        if (sscanf(linha, "%d", &valor) == 1)
            return valor;
        printf("Valor invalido, digite um numero inteiro.\n");
    }
}

static float lerPreco(const char *mensagem)
{
    char linha[32];
    float valor;

    while (1)
    {
        printf("%s", mensagem);
        lerTexto(linha, sizeof(linha));
        if (sscanf(linha, "%f", &valor) == 1 && valor > 0)
            return valor;
        printf("Preco invalido, digite um valor maior que zero.\n");
    }
}

static void lerDadosProduto(Produto *p)
{
    do
    {
        printf("Nome: ");
        lerTexto(p->nome, TAM_NOME);
    } while (strlen(p->nome) == 0);

    p->preco = lerPreco("Preco: ");
    p->idFornecedor = lerInteiro("ID do fornecedor: ");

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

    for (int i = pos; i < totalProdutos - 1; i++)
    {
        produtos[i] = produtos[i + 1];
    }
    totalProdutos--;

    printf("Produto removido.\n");
}
