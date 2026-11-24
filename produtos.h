#ifndef PRODUTOS_H
#define PRODUTOS_H

#define MAX_PRODUTOS 100
#define TAM_NOME 50
#define TAM_CATEGORIA 30

typedef struct
{
    int id;
    char nome[TAM_NOME];
    float preco;
    int idFornecedor;
    char categoria[TAM_CATEGORIA];
} Produto;

void cadastrarProduto(void);
void listarProdutos(void);
int buscarProdutoPorId(int id);
void editarProduto(int id);
void removerProduto(int id);

void lerTexto(char *destino, int tamanho);
int lerInteiro(const char *mensagem);

#endif
