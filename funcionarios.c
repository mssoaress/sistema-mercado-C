#include <stdio.h>
#include "funcionarios.h"
#include "entrada.h"

static Funcionario funcionarios[MAX_FUNCIONARIOS];
static int totalFuncionarios = 0;
static int proximoId = 1;

static void lerDadosFuncionario(Funcionario *f)
{
    lerTextoObrigatorio("Nome: ", f->nome, TAM_NOME_FUNCIONARIO);
    lerTextoObrigatorio("Cargo: ", f->cargo, TAM_CARGO);
    f->salario = lerValorPositivo("Salario: ");
}

void cadastrarFuncionario(void)
{
    if (totalFuncionarios >= MAX_FUNCIONARIOS)
    {
        printf("Limite de funcionarios atingido.\n");
        return;
    }

    Funcionario novo;
    lerDadosFuncionario(&novo);
    novo.id = proximoId++;

    funcionarios[totalFuncionarios] = novo;
    totalFuncionarios++;

    printf("Funcionario cadastrado com ID %d.\n", novo.id);
}

void listarFuncionarios(void)
{
    if (totalFuncionarios == 0)
    {
        printf("Nenhum funcionario cadastrado.\n");
        return;
    }

    printf("\n%-4s %-30s %-20s %10s\n", "ID", "Nome", "Cargo", "Salario");
    for (int i = 0; i < totalFuncionarios; i++)
    {
        printf("%-4d %-30s %-20s %10.2f\n",
               funcionarios[i].id,
               funcionarios[i].nome,
               funcionarios[i].cargo,
               funcionarios[i].salario);
    }
}

/* retorna a posicao do funcionario no vetor, ou -1 se nao existir */
int buscarFuncionarioPorId(int id)
{
    for (int i = 0; i < totalFuncionarios; i++)
    {
        if (funcionarios[i].id == id)
            return i;
    }
    return -1;
}

void editarFuncionario(int id)
{
    int pos = buscarFuncionarioPorId(id);
    if (pos == -1)
    {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    printf("Editando funcionario %d (%s)\n", funcionarios[pos].id, funcionarios[pos].nome);
    lerDadosFuncionario(&funcionarios[pos]);
    printf("Funcionario atualizado.\n");
}

void removerFuncionario(int id)
{
    int pos = buscarFuncionarioPorId(id);
    if (pos == -1)
    {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    for (int i = pos; i < totalFuncionarios - 1; i++)
    {
        funcionarios[i] = funcionarios[i + 1];
    }
    totalFuncionarios--;

    printf("Funcionario removido.\n");
}
