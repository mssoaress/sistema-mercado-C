#ifndef PRODUTOS_H
#define PRODUTOS_H

#define MAX_PRODUTOS 100
#define TAM_NOME 50

typedef struct
{
    int id;
    char nome[TAM_NOME];
    float preco;
    int idFornecedor;
    char categoria[30];
} Produto;

void cadastrarProduto();
void listarProdutos();
int buscarProdutoPorId(int id);
void editarProduto(int id);
void removerProduto(int id);

#endif