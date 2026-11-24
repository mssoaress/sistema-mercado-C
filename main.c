#include <stdio.h>
#include "produtos.h"

int main(void)
{
    int opcao;

    do
    {
        printf("\n===== SISTEMA DE MERCADO =====\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Buscar produto\n");
        printf("4 - Editar produto\n");
        printf("5 - Remover produto\n");
        printf("0 - Sair\n");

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
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
