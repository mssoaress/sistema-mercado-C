#ifndef ENTRADA_H
#define ENTRADA_H

void lerTexto(char *destino, int tamanho);
void lerTextoObrigatorio(const char *mensagem, char *destino, int tamanho);
int lerInteiro(const char *mensagem);
int lerInteiroPositivo(const char *mensagem);
float lerValorPositivo(const char *mensagem);

#endif
