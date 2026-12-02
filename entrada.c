#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entrada.h"

void lerTexto(char *destino, int tamanho)
{
    if (fgets(destino, tamanho, stdin) == NULL)
    {
        printf("\nEntrada encerrada.\n");
        exit(0);
    }

    size_t fim = strcspn(destino, "\n");
    if (destino[fim] == '\n')
    {
        destino[fim] = '\0';
    }
    else
    {
        /* texto maior que o campo: descarta o resto da linha */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

void lerTextoObrigatorio(const char *mensagem, char *destino, int tamanho)
{
    do
    {
        printf("%s", mensagem);
        lerTexto(destino, tamanho);
    } while (strlen(destino) == 0);
}

int lerInteiro(const char *mensagem)
{
    char linha[32];
    int valor;

    while (1)
    {
        printf("%s", mensagem);
        lerTexto(linha, sizeof(linha));
        if (sscanf(linha, "%d", &valor) == 1)
            return valor;
        printf("Valor invalido, digite um numero inteiro.\n");
    }
}

int lerInteiroPositivo(const char *mensagem)
{
    int valor = lerInteiro(mensagem);
    while (valor <= 0)
    {
        printf("Digite um numero maior que zero.\n");
        valor = lerInteiro(mensagem);
    }
    return valor;
}

float lerValorPositivo(const char *mensagem)
{
    char linha[32];
    float valor;

    while (1)
    {
        printf("%s", mensagem);
        lerTexto(linha, sizeof(linha));

        /* aceita 4,99 alem de 4.99 */
        char *virgula = strchr(linha, ',');
        if (virgula != NULL)
            *virgula = '.';

        if (sscanf(linha, "%f", &valor) == 1 && valor > 0)
            return valor;
        printf("Valor invalido, digite um numero maior que zero.\n");
    }
}
