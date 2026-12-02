#include <stdio.h>
#include <time.h>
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
        return "Invalido";
    }
}

static int buscarVendaPorId(int id)
{
    for (int i = 0; i < totalVendas; i++)
    {
        if (vendas[i].id == id)
            return i;
    }
    return -1;
}

/* quanto desse produto ja foi colocado na venda, pra nao passar do estoque */
static int quantidadeNaVenda(Venda *v, int produtoId)
{
    int soma = 0;
    for (int i = 0; i < v->numItens; i++)
    {
        if (v->itens[i].produtoId == produtoId)
            soma += v->itens[i].quantidade;
    }
    return soma;
}

static void mostrarData(time_t data)
{
    char texto[20];
    strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M", localtime(&data));
    printf("%s", texto);
}

void registrarVenda(void)
{
    if (totalVendas >= MAX_VENDAS)
    {
        printf("Limite de vendas atingido.\n");
        return;
    }

    Venda nova;
    nova.numItens = 0;
    nova.total = 0;
    nova.cancelada = 0;

    nova.funcionarioId = lerInteiro("ID do funcionario: ");
    if (buscarFuncionarioPorId(nova.funcionarioId) == -1)
    {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    printf("\nAdicione os produtos (digite 0 no ID pra terminar)\n");
    while (nova.numItens < MAX_ITENS_VENDA)
    {
        int produtoId = lerInteiro("ID do produto: ");
        if (produtoId == 0)
            break;

        if (buscarProdutoPorId(produtoId) == -1)
        {
            printf("Produto nao encontrado.\n");
            continue;
        }

        int quantidade = lerInteiroPositivo("Quantidade: ");

        int disponivel = estoqueQuantidade(produtoId) - quantidadeNaVenda(&nova, produtoId);
        if (quantidade > disponivel)
        {
            printf("Estoque insuficiente, so tem %d.\n", disponivel);
            continue;
        }

        float preco = precoDoProduto(produtoId);

        nova.itens[nova.numItens].produtoId = produtoId;
        nova.itens[nova.numItens].quantidade = quantidade;
        nova.itens[nova.numItens].precoUnitario = preco;
        nova.numItens++;
        nova.total += quantidade * preco;

        printf("Adicionado: %d x R$ %.2f. Total ate agora: R$ %.2f\n", quantidade, preco, nova.total);
    }

    if (nova.numItens == 0)
    {
        printf("Nenhum produto adicionado, venda cancelada.\n");
        return;
    }

    printf("1 - Dinheiro\n2 - Cartao\n3 - Pix\n");
    nova.formaPagamento = lerInteiro("Forma de pagamento: ");
    while (nova.formaPagamento < 1 || nova.formaPagamento > 3)
    {
        printf("Opcao invalida.\n");
        nova.formaPagamento = lerInteiro("Forma de pagamento: ");
    }

    printf("\nTotal: R$ %.2f no %s\n", nova.total, nomePagamento(nova.formaPagamento));
    if (lerInteiro("Confirmar venda? (1 - Sim / 0 - Nao): ") != 1)
    {
        printf("Venda cancelada.\n");
        return;
    }

    for (int i = 0; i < nova.numItens; i++)
    {
        estoqueBaixar(nova.itens[i].produtoId, nova.itens[i].quantidade);
    }

    nova.id = proximoId++;
    nova.data = time(NULL);

    vendas[totalVendas] = nova;
    totalVendas++;

    printf("Venda %d registrada.\n", nova.id);
}

void listarVendas(void)
{
    if (totalVendas == 0)
    {
        printf("Nenhuma venda registrada.\n");
        return;
    }

    printf("\n%-4s %-17s %-12s %-6s %-10s %-12s %s\n",
           "ID", "Data", "Funcionario", "Itens", "Pagamento", "Total", "Status");
    for (int i = 0; i < totalVendas; i++)
    {
        printf("%-4d ", vendas[i].id);
        mostrarData(vendas[i].data);
        printf("  %-12d %-6d %-10s R$ %-9.2f %s\n",
               vendas[i].funcionarioId,
               vendas[i].numItens,
               nomePagamento(vendas[i].formaPagamento),
               vendas[i].total,
               vendas[i].cancelada ? "Cancelada" : "OK");
    }
}

void detalharVenda(int id)
{
    int pos = buscarVendaPorId(id);
    if (pos == -1)
    {
        printf("Venda nao encontrada.\n");
        return;
    }

    Venda *v = &vendas[pos];

    printf("\nVenda %d\n", v->id);
    printf("Data: ");
    mostrarData(v->data);
    printf("\nFuncionario: %d\n", v->funcionarioId);
    printf("Pagamento: %s\n", nomePagamento(v->formaPagamento));
    if (v->cancelada)
        printf("Status: Cancelada\n");
    else
        printf("Status: OK\n");

    printf("\n%-10s %-6s %-12s %s\n", "Produto", "Qtd", "Preco", "Subtotal");
    for (int i = 0; i < v->numItens; i++)
    {
        printf("%-10d %-6d R$ %-9.2f R$ %.2f\n",
               v->itens[i].produtoId,
               v->itens[i].quantidade,
               v->itens[i].precoUnitario,
               v->itens[i].quantidade * v->itens[i].precoUnitario);
    }

    printf("\nTotal: R$ %.2f\n", v->total);
}

void cancelarVenda(int id)
{
    int pos = buscarVendaPorId(id);
    if (pos == -1)
    {
        printf("Venda nao encontrada.\n");
        return;
    }

    if (vendas[pos].cancelada)
    {
        printf("Essa venda ja foi cancelada.\n");
        return;
    }

    /* se algum produto foi removido nao tem como devolver pro estoque */
    for (int i = 0; i < vendas[pos].numItens; i++)
    {
        if (buscarProdutoPorId(vendas[pos].itens[i].produtoId) == -1)
        {
            printf("Nao da pra cancelar, o produto %d foi removido.\n", vendas[pos].itens[i].produtoId);
            return;
        }
    }

    /* os produtos voltam pro estoque */
    for (int i = 0; i < vendas[pos].numItens; i++)
    {
        estoqueAdicionar(vendas[pos].itens[i].produtoId, vendas[pos].itens[i].quantidade);
    }

    vendas[pos].cancelada = 1;
    printf("Venda %d cancelada.\n", id);
}

void relatorioVendas(void)
{
    int concluidas = 0;
    int canceladas = 0;
    float faturamento = 0;
    float dinheiro = 0, cartao = 0, pix = 0;

    for (int i = 0; i < totalVendas; i++)
    {
        if (vendas[i].cancelada)
        {
            canceladas++;
            continue;
        }

        concluidas++;
        faturamento += vendas[i].total;

        if (vendas[i].formaPagamento == 1)
            dinheiro += vendas[i].total;
        else if (vendas[i].formaPagamento == 2)
            cartao += vendas[i].total;
        else
            pix += vendas[i].total;
    }

    printf("\n----- RELATORIO DE VENDAS -----\n");
    printf("Vendas concluidas: %d\n", concluidas);
    printf("Vendas canceladas: %d\n", canceladas);
    printf("Faturamento: R$ %.2f\n", faturamento);
    if (concluidas > 0)
        printf("Media por venda: R$ %.2f\n", faturamento / concluidas);
    printf("Dinheiro: R$ %.2f\n", dinheiro);
    printf("Cartao: R$ %.2f\n", cartao);
    printf("Pix: R$ %.2f\n", pix);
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
