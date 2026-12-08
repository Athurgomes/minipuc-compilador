#ifndef AST_H
#define AST_H

#include "lexico.h"

typedef enum {
    N_PROGRAMA, N_DECL, N_ATRIB, N_ESCREVA, N_SE, N_ENQUANTO,
    N_BINOP, N_MENOS_UNARIO, N_NUM_INT, N_NUM_REAL, N_ID, N_TEXTO
} TipoNo;

typedef struct No {
    TipoNo     tipo;
    int        linha;
    char       nome[MAX_LEXEMA];  /* variável (DECL, ATRIB, ID) ou conteúdo do TEXTO */
    TipoToken  op;                /* BINOP: operador · DECL: T_INTEIRO ou T_REAL */
    double     valor;             /* NUM_INT e NUM_REAL */
    struct No *a, *b, *c;         /* filhos, ver tabela */
    struct No *prox;              /* próximo comando da mesma lista */
} No;

#endif
