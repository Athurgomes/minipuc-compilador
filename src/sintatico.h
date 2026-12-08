#ifndef SINTATICO_H
#define SINTATICO_H

#include "ast.h"

/* Descida recursiva LL(1). Monta a árvore e devolve a raiz (N_PROGRAMA).
   Em caso de erro, imprime a mensagem (seção 6) e devolve NULL. */
No  *analisar_sintatico(const ListaTokens *tokens);

/* Imprime a árvore indentada (seção 6). */
void imprimir_arvore(const No *raiz);

#endif
