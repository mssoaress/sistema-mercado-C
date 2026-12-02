#ifndef FORNECEDORES_H
#define FORNECEDORES_H

#define MAX_FORNECEDORES 100
#define TAM_NOME_FORNECEDOR 60
#define TAM_CNPJ 20
#define TAM_TELEFONE 20
#define TAM_EMAIL 60

typedef struct
{
    int id;
    char nome[TAM_NOME_FORNECEDOR];
    char cnpj[TAM_CNPJ];
    char telefone[TAM_TELEFONE];
    char email[TAM_EMAIL];
} Fornecedor;

void cadastrarFornecedor(void);
void listarFornecedores(void);
int buscarFornecedorPorId(int id);
void editarFornecedor(int id);
void removerFornecedor(int id);
void menuFornecedores(void);

#endif
