#include <stdio.h>
#include <string.h>
#include "fornecedores.h"
#include "produtos.h"
#include "entrada.h"

static Fornecedor fornecedores[MAX_FORNECEDORES];
static int totalFornecedores = 0;
static int proximoId = 1;

void cadastrarFornecedor(void)
{
    if (totalFornecedores >= MAX_FORNECEDORES)
    {
        printf("Limite de fornecedores atingido.\n");
        return;
    }

    Fornecedor novo;
    lerTextoObrigatorio("Nome: ", novo.nome, TAM_NOME_FORNECEDOR);

    printf("CNPJ: ");
    lerTexto(novo.cnpj, TAM_CNPJ);

    printf("Telefone: ");
    lerTexto(novo.telefone, TAM_TELEFONE);

    printf("Email: ");
    lerTexto(novo.email, TAM_EMAIL);

    novo.id = proximoId++;

    fornecedores[totalFornecedores] = novo;
    totalFornecedores++;

    printf("Fornecedor cadastrado com ID %d.\n", novo.id);
}

void listarFornecedores(void)
{
    if (totalFornecedores == 0)
    {
        printf("Nenhum fornecedor cadastrado.\n");
        return;
    }

    printf("\n%-4s %-25s %-20s %-15s %s\n", "ID", "Nome", "CNPJ", "Telefone", "Email");
    for (int i = 0; i < totalFornecedores; i++)
    {
        printf("%-4d %-25s %-20s %-15s %s\n",
               fornecedores[i].id,
               fornecedores[i].nome,
               fornecedores[i].cnpj,
               fornecedores[i].telefone,
               fornecedores[i].email);
    }
}

/* retorna a posicao do fornecedor no vetor, ou -1 se nao existir */
int buscarFornecedorPorId(int id)
{
    for (int i = 0; i < totalFornecedores; i++)
    {
        if (fornecedores[i].id == id)
            return i;
    }
    return -1;
}

/* se o usuario so der enter, mantem o que ja estava */
static void lerCampoOpcional(const char *mensagem, char *campo, int tamanho)
{
    char novoValor[TAM_EMAIL];

    printf("%s", mensagem);
    lerTexto(novoValor, tamanho);
    if (strlen(novoValor) > 0)
        strcpy(campo, novoValor);
}

void editarFornecedor(int id)
{
    int pos = buscarFornecedorPorId(id);
    if (pos == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }

    printf("Editando fornecedor %d (%s)\n", fornecedores[pos].id, fornecedores[pos].nome);
    printf("Aperte enter pra deixar como esta.\n");

    printf("Nome atual: %s\n", fornecedores[pos].nome);
    lerCampoOpcional("Novo nome: ", fornecedores[pos].nome, TAM_NOME_FORNECEDOR);

    printf("CNPJ atual: %s\n", fornecedores[pos].cnpj);
    lerCampoOpcional("Novo CNPJ: ", fornecedores[pos].cnpj, TAM_CNPJ);

    printf("Telefone atual: %s\n", fornecedores[pos].telefone);
    lerCampoOpcional("Novo telefone: ", fornecedores[pos].telefone, TAM_TELEFONE);

    printf("Email atual: %s\n", fornecedores[pos].email);
    lerCampoOpcional("Novo email: ", fornecedores[pos].email, TAM_EMAIL);

    printf("Fornecedor atualizado.\n");
}

void removerFornecedor(int id)
{
    int pos = buscarFornecedorPorId(id);
    if (pos == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }

    if (fornecedorTemProdutos(id))
    {
        printf("Nao da pra remover, tem produto usando esse fornecedor.\n");
        return;
    }

    for (int i = pos; i < totalFornecedores - 1; i++)
    {
        fornecedores[i] = fornecedores[i + 1];
    }
    totalFornecedores--;

    printf("Fornecedor removido.\n");
}

void menuFornecedores(void)
{
    int opcao;

    do
    {
        printf("\n----- FORNECEDORES -----\n");
        printf("1 - Cadastrar fornecedor\n");
        printf("2 - Listar fornecedores\n");
        printf("3 - Buscar fornecedor\n");
        printf("4 - Editar fornecedor\n");
        printf("5 - Remover fornecedor\n");
        printf("0 - Voltar\n");

        opcao = lerInteiro("Opcao: ");

        switch (opcao)
        {
        case 1:
            cadastrarFornecedor();
            break;
        case 2:
            listarFornecedores();
            break;
        case 3:
        {
            int pos = buscarFornecedorPorId(lerInteiro("ID do fornecedor: "));
            if (pos == -1)
                printf("Fornecedor nao encontrado.\n");
            else
                printf("Fornecedor %d: %s - %s\n", fornecedores[pos].id,
                       fornecedores[pos].nome, fornecedores[pos].telefone);
            break;
        }
        case 4:
            editarFornecedor(lerInteiro("ID do fornecedor: "));
            break;
        case 5:
            removerFornecedor(lerInteiro("ID do fornecedor: "));
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}
