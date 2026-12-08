/* semantico.h */
#ifndef SEMANTICO_H
#define SEMANTICO_H
#include "ast.h"

/* Confere as 3 regras semânticas percorrendo a árvore.
   Imprime TODOS os erros encontrados ou, se não houver nenhum,
   a tabela de símbolos (seção 6). Retorna o número de erros. */
int analisar_semantica(const No *programa);

#endif
