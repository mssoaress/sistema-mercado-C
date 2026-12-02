#ifndef ESTOQUE_H
#define ESTOQUE_H

#define MAX_ITENS_ESTOQUE 200

typedef struct
{
    int produtoId;
    int quantidade;
    int minimo;
    int ativo;
} ItemEstoque;

int estoqueAdicionar(int produtoId, int quantidade);
int estoqueBaixar(int produtoId, int quantidade);
int estoqueQuantidade(int produtoId);

void registrarEntradaEstoque(void);
void registrarSaidaEstoque(void);
void listarEstoque(void);
void listarEstoqueBaixo(void);
void menuEstoque(void);

#endif