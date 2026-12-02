#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vendas.h"
#include "produtos.h"
#include "funcionarios.h"
#include "estoque.h"
#include "entrada.h"

static Venda vendas[MAX_VENDAS];
static int totalVendas = 0;
static int proximoId = 1;

static const char *nomePagamento(int forma)
{
    switch (forma)
    {
    case 1:
        return "Dinheiro";
    case 2:
        return "Cartao";
    case 3:
        return "Pix";
    default:
        return "?";
    }
}

static double vendaLerPreco(const char *msg)
{
    char buf[40];
    printf("%s", msg);
    if (fgets(buf, sizeof buf, stdin) == NULL)
        return -1.0;
    for (char *p = buf; *p; p++)
        if (*p == ',')
            *p = '.';

    char *fim;
    double v = strtod(buf, &fim);
    if (fim == buf)
        return -1.0;
    return v;
}

static int indiceVenda(int id)
{
    for (int i = 0; i < totalVendas; i++)
        if (vendas[i].id == id)
            return i;
    return -1;
}

static int quantidadeNoCarrinho(const Venda *v, int produtoId)
{
    int soma = 0;
    for (int i = 0; i < v->numItens; i++)
        if (v->itens[i].produtoId == produtoId)
            soma += v->itens[i].quantidade;
    return soma;
}

static void imprimirData(time_t t)
{
    char buf[32];
    struct tm *info = localtime(&t);
    strftime(buf, sizeof buf, "%d/%m/%Y %H:%M", info);
    printf("%s", buf);
}

void registrarVenda(void)
{
    if (totalVendas >= MAX_VENDAS)
    {
        printf("Limite de vendas atingido.\n");
        return;
    }

    Venda v;
    memset(&v, 0, sizeof v);

    v.funcionarioId = lerInteiro("ID do funcionario (operador): ");
    if (buscarFuncionarioPorId(v.funcionarioId) == -1)
    {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    printf("\n--- Adicione os itens (ID 0 para finalizar) ---\n");
    while (v.numItens < MAX_ITENS_VENDA)
    {
        int produtoId = lerInteiro("ID do produto: ");
        if (produtoId == 0)
            break;

        if (buscarProdutoPorId(produtoId) == -1)
        {
            printf("Produto nao encontrado.\n");
            continue;
        }

        int qtd = lerInteiro("Quantidade: ");
        if (qtd <= 0)
        {
            printf("Quantidade invalida.\n");
            continue;
        }

        int disponivel = estoqueQuantidade(produtoId) - quantidadeNoCarrinho(&v, produtoId);
        if (qtd > disponivel)
        {
            printf("Estoque insuficiente (disponivel: %d).\n", disponivel);
            continue;
        }

        /* Se sua struct Produto tiver preco, troque esta linha por ele */
        double preco = vendaLerPreco("Preco unitario: R$ ");
        if (preco < 0)
        {
            printf("Preco invalido.\n");
            continue;
        }

        ItemVenda *it = &v.itens[v.numItens++];
        it->produtoId = produtoId;
        it->quantidade = qtd;
        it->precoUnitario = preco;
        v.total += qtd * preco;

        printf("Item adicionado. Subtotal da venda: R$ %.2f\n", v.total);
    }

    if (v.numItens == 0)
    {
        printf("Venda vazia, cancelada.\n");
        return;
    }

    do
    {
        printf("Pagamento: 1-Dinheiro 2-Cartao 3-Pix\n");
        v.formaPagamento = lerInteiro("Forma de pagamento: ");
    } while (v.formaPagamento < 1 || v.formaPagamento > 3);

    printf("\nTotal a pagar: R$ %.2f (%s)\n", v.total, nomePagamento(v.formaPagamento));
    if (lerInteiro("Confirmar venda? (1-Sim / 0-Nao): ") != 1)
    {
        printf("Venda cancelada.\n");
        return;
    }

    /* Baixa no estoque (ja validado acima) */
    for (int i = 0; i < v.numItens; i++)
        estoqueBaixar(v.itens[i].produtoId, v.itens[i].quantidade);

    v.id = proximoId++;
    v.data = time(NULL);
    v.cancelada = 0;
    vendas[totalVendas++] = v;

    printf("Venda %d registrada com sucesso.\n", v.id);
}

void listarVendas(void)
{
    if (totalVendas == 0)
    {
        printf("Nenhuma venda registrada.\n");
        return;
    }

    printf("\n%-5s %-17s %-6s %-6s %-10s %-12s %s\n",
           "ID", "Data", "Func.", "Itens", "Pagamento", "Total", "Status");
    for (int i = 0; i < totalVendas; i++)
    {
        const Venda *v = &vendas[i];
        printf("%-5d ", v->id);
        imprimirData(v->data);
        printf("   %-6d %-6d %-10s R$ %-9.2f %s\n",
               v->funcionarioId, v->numItens, nomePagamento(v->formaPagamento),
               v->total, v->cancelada ? "CANCELADA" : "OK");
    }
}

void detalharVenda(int id)
{
    int idx = indiceVenda(id);
    if (idx == -1)
    {
        printf("Venda nao encontrada.\n");
        return;
    }

    const Venda *v = &vendas[idx];
    printf("\n=== Venda %d ===\nData: ", v->id);
    imprimirData(v->data);
    printf("\nFuncionario: %d\nPagamento: %s\nStatus: %s\n",
           v->funcionarioId, nomePagamento(v->formaPagamento),
           v->cancelada ? "CANCELADA" : "Concluida");

    printf("\n%-10s %-6s %-12s %s\n", "Produto", "Qtd", "Unitario", "Subtotal");
    for (int i = 0; i < v->numItens; i++)
        printf("%-10d %-6d R$ %-9.2f R$ %.2f\n",
               v->itens[i].produtoId, v->itens[i].quantidade,
               v->itens[i].precoUnitario,
               v->itens[i].quantidade * v->itens[i].precoUnitario);

    printf("\nTOTAL: R$ %.2f\n", v->total);
}

void cancelarVenda(int id)
{
    int idx = indiceVenda(id);
    if (idx == -1)
    {
        printf("Venda nao encontrada.\n");
        return;
    }

    Venda *v = &vendas[idx];
    if (v->cancelada)
    {
        printf("Esta venda ja foi cancelada.\n");
        return;
    }

    /* Devolve os itens ao estoque */
    for (int i = 0; i < v->numItens; i++)
        estoqueAdicionar(v->itens[i].produtoId, v->itens[i].quantidade);

    v->cancelada = 1;
    printf("Venda %d cancelada e estoque restaurado.\n", id);
}

void relatorioVendas(void)
{
    int validas = 0, canceladas = 0;
    double faturamento = 0.0;
    double porPagamento[4] = {0};

    for (int i = 0; i < totalVendas; i++)
    {
        if (vendas[i].cancelada)
        {
            canceladas++;
            continue;
        }
        validas++;
        faturamento += vendas[i].total;
        porPagamento[vendas[i].formaPagamento] += vendas[i].total;
    }

    printf("\n--- RELATORIO DE VENDAS ---\n");
    printf("Vendas concluidas: %d\n", validas);
    printf("Vendas canceladas: %d\n", canceladas);
    printf("Faturamento total: R$ %.2f\n", faturamento);
    if (validas > 0)
        printf("Ticket medio:      R$ %.2f\n", faturamento / validas);
    printf("  Dinheiro: R$ %.2f\n", porPagamento[1]);
    printf("  Cartao:   R$ %.2f\n", porPagamento[2]);
    printf("  Pix:      R$ %.2f\n", porPagamento[3]);
}

void menuVendas(void)
{
    int opcao;

    do
    {
        printf("\n----- VENDAS -----\n");
        printf("1 - Registrar venda\n");
        printf("2 - Listar vendas\n");
        printf("3 - Detalhar venda\n");
        printf("4 - Cancelar venda\n");
        printf("5 - Relatorio de vendas\n");
        printf("0 - Voltar\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            registrarVenda();
            break;
        case 2:
            listarVendas();
            break;
        case 3:
            detalharVenda(lerInteiro("ID da venda: "));
            break;
        case 4:
            cancelarVenda(lerInteiro("ID da venda: "));
            break;
        case 5:
            relatorioVendas();
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}