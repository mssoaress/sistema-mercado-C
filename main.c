#include <stdio.h>
#include "produtos.h"
#include "funcionarios.h"
#include "fornecedores.h"
#include "entrada.h"
#include "estoque.h"
#include "vendas.h"

static void menuProdutos(void)
{
    int opcao;

    do
    {
        printf("\n----- PRODUTOS -----\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Buscar produto\n");
        printf("4 - Editar produto\n");
        printf("5 - Remover produto\n");
        printf("0 - Voltar\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            cadastrarProduto();
            break;
        case 2:
            listarProdutos();
            break;
        case 3:
        {
            int id = lerInteiro("ID do produto: ");
            if (buscarProdutoPorId(id) == -1)
                printf("Produto nao encontrado.\n");
            else
                printf("Produto %d encontrado.\n", id);
            break;
        }
        case 4:
            editarProduto(lerInteiro("ID do produto: "));
            break;
        case 5:
            removerProduto(lerInteiro("ID do produto: "));
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

static void menuFuncionarios(void)
{
    int opcao;

    do
    {
        printf("\n----- FUNCIONARIOS -----\n");
        printf("1 - Cadastrar funcionario\n");
        printf("2 - Listar funcionarios\n");
        printf("3 - Buscar funcionario\n");
        printf("4 - Editar funcionario\n");
        printf("5 - Remover funcionario\n");
        printf("0 - Voltar\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            cadastrarFuncionario();
            break;
        case 2:
            listarFuncionarios();
            break;
        case 3:
        {
            int id = lerInteiro("ID do funcionario: ");
            if (buscarFuncionarioPorId(id) == -1)
                printf("Funcionario nao encontrado.\n");
            else
                printf("Funcionario %d encontrado.\n", id);
            break;
        }
        case 4:
            editarFuncionario(lerInteiro("ID do funcionario: "));
            break;
        case 5:
            removerFuncionario(lerInteiro("ID do funcionario: "));
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

/* menuFornecedores() -> fornecedores.c
   menuEstoque()      -> estoque.c
   menuVendas()       -> vendas.c      */

int main(void)
{
    int opcao;

    do
    {
        printf("\n===== SISTEMA DE MERCADO =====\n");
        printf("1 - Produtos\n");
        printf("2 - Funcionarios\n");
        printf("3 - Fornecedores\n");
        printf("4 - Estoque\n");
        printf("5 - Vendas\n");
        printf("0 - Sair\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            menuProdutos();
            break;
        case 2:
            menuFuncionarios();
            break;
        case 3:
            menuFornecedores();
            break;
        case 4:
            menuEstoque();
            break;
        case 5:
            menuVendas();
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}