#ifndef FORNECEDORES_H
#define FORNECEDORES_H

#define MAX_FORNECEDORES 100

typedef struct
{
    int id;
    char nome[60];
    char cnpj[20];
    char telefone[20];
    char email[60];
    int ativo;
} Fornecedor;

void cadastrarFornecedor(void);
void listarFornecedores(void);
int buscarFornecedorPorId(int id);
void editarFornecedor(int id);
void removerFornecedor(int id);
void menuFornecedores(void);

#endif