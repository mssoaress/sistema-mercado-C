#include <stdio.h>
#include <string.h>
#include "fornecedores.h"
#include "entrada.h"

static Fornecedor fornecedores[MAX_FORNECEDORES];
static int totalFornecedores = 0;
static int proximoId = 1;

static void fornLerTexto(const char *msg, char *dest, size_t tam)
{
    printf("%s", msg);
    if (fgets(dest, (int)tam, stdin) == NULL)
    {
        dest[0] = '\0';
        return;
    }
    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n')
        dest[len - 1] = '\0';
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

int buscarFornecedorPorId(int id)
{
    for (int i = 0; i < totalFornecedores; i++)
        if (fornecedores[i].ativo && fornecedores[i].id == id)
            return i;
    return -1;
}

void cadastrarFornecedor(void)
{
    if (totalFornecedores >= MAX_FORNECEDORES)
    {
        printf("Limite de fornecedores atingido.\n");
        return;
    }

    Fornecedor f;
    f.id = proximoId;
    f.ativo = 1;

    fornLerTexto("Nome: ", f.nome, sizeof f.nome);
    if (f.nome[0] == '\0')
    {
        printf("O nome nao pode ser vazio.\n");
        return;
    }
    fornLerTexto("CNPJ: ", f.cnpj, sizeof f.cnpj);
    fornLerTexto("Telefone: ", f.telefone, sizeof f.telefone);
    fornLerTexto("Email: ", f.email, sizeof f.email);

    fornecedores[totalFornecedores++] = f;
    proximoId++;
    printf("Fornecedor cadastrado com ID %d.\n", f.id);
}

void listarFornecedores(void)
{
    int encontrados = 0;

    printf("\n%-5s %-25s %-20s %-15s %s\n", "ID", "Nome", "CNPJ", "Telefone", "Email");
    for (int i = 0; i < totalFornecedores; i++)
    {
        if (!fornecedores[i].ativo)
            continue;
        printf("%-5d %-25s %-20s %-15s %s\n",
               fornecedores[i].id, fornecedores[i].nome, fornecedores[i].cnpj,
               fornecedores[i].telefone, fornecedores[i].email);
        encontrados++;
    }
    if (!encontrados)
        printf("Nenhum fornecedor cadastrado.\n");
}

void editarFornecedor(int id)
{
    int idx = buscarFornecedorPorId(id);
    if (idx == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }

    char buf[60];
    Fornecedor *f = &fornecedores[idx];

    printf("(Deixe vazio para manter o valor atual)\n");

    printf("Nome atual: %s\n", f->nome);
    fornLerTexto("Novo nome: ", buf, sizeof buf);
    if (buf[0])
        strcpy(f->nome, buf);

    printf("CNPJ atual: %s\n", f->cnpj);
    fornLerTexto("Novo CNPJ: ", buf, sizeof f->cnpj);
    if (buf[0])
        strcpy(f->cnpj, buf);

    printf("Telefone atual: %s\n", f->telefone);
    fornLerTexto("Novo telefone: ", buf, sizeof f->telefone);
    if (buf[0])
        strcpy(f->telefone, buf);

    printf("Email atual: %s\n", f->email);
    fornLerTexto("Novo email: ", buf, sizeof buf);
    if (buf[0])
        strcpy(f->email, buf);

    printf("Fornecedor atualizado.\n");
}

void removerFornecedor(int id)
{
    int idx = buscarFornecedorPorId(id);
    if (idx == -1)
    {
        printf("Fornecedor nao encontrado.\n");
        return;
    }
    fornecedores[idx].ativo = 0;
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
            int id = lerInteiro("ID do fornecedor: ");
            int idx = buscarFornecedorPorId(id);
            if (idx == -1)
                printf("Fornecedor nao encontrado.\n");
            else
                printf("Fornecedor %d: %s (%s)\n", id,
                       fornecedores[idx].nome, fornecedores[idx].telefone);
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