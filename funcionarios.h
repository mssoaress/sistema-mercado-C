#ifndef FUNCIONARIOS_H
#define FUNCIONARIOS_H

#define MAX_FUNCIONARIOS 50
#define TAM_NOME_FUNCIONARIO 50
#define TAM_CARGO 30

typedef struct
{
    int id;
    char nome[TAM_NOME_FUNCIONARIO];
    char cargo[TAM_CARGO];
    float salario;
} Funcionario;

void cadastrarFuncionario(void);
void listarFuncionarios(void);
int buscarFuncionarioPorId(int id);
void editarFuncionario(int id);
void removerFuncionario(int id);

#endif
