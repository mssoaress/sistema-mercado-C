#ifndef VENDAS_H
#define VENDAS_H

#include <time.h>

#define MAX_VENDAS 500
#define MAX_ITENS_VENDA 30

typedef struct
{
    int produtoId;
    int quantidade;
    double precoUnitario;
} ItemVenda;

typedef struct
{
    int id;
    int funcionarioId;
    int formaPagamento;
    ItemVenda itens[MAX_ITENS_VENDA];
    int numItens;
    double total;
    time_t data;
    int cancelada;
} Venda;

void registrarVenda(void);
void listarVendas(void);
void detalharVenda(int id);
void cancelarVenda(int id);
void relatorioVendas(void);
void menuVendas(void);

#endif