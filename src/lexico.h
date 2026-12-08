#ifndef LEXICO_H
#define LEXICO_H

#include "preprocessador.h"

typedef enum {
    /* palavras reservadas */
    T_INICIO /* jornada */, T_FIM /* fimjornada */, T_INTEIRO, T_REAL,
    T_ESCREVA /* zoltraak */, T_SE, T_ENTAO, T_SENAO, T_FIMSE,
    T_ENQUANTO /* estude */, T_FACA, T_FIMENQUANTO /* fimestudo */,
    /* valores */
    T_ID, T_NUM_INT, T_NUM_REAL, T_TEXTO,
    /* operadores */
    T_ATRIB, T_MAIS, T_MENOS, T_MULT, T_DIV,
    T_MENOR, T_MAIOR, T_MENOR_IGUAL, T_MAIOR_IGUAL, T_IGUAL, T_DIFERENTE,
    /* delimitadores */
    T_PONTO_VIRGULA, T_ABRE_PAR, T_FECHA_PAR,
    /* fim da lista */
    T_EOF
} TipoToken;

#define MAX_LEXEMA 128

typedef struct {
    TipoToken tipo;
    char      lexema[MAX_LEXEMA];
    int       linha;               /* linha_original de onde o token veio */
} Token;

typedef struct {
    Token *v;     /* alocado com malloc pelo léxico; ninguém precisa liberar */
    int    qtd;   /* inclui o T_EOF */
} ListaTokens;

/* Transforma as linhas limpas em tokens. Imprime a lista de tokens
   e os erros léxicos no formato da seção 6.
   Retorna o número de erros léxicos (0 = tudo certo). */
int analisar_lexico(const LinhaLimpa *linhas, int n, ListaTokens *saida);

/* Nome da classe do token, usado na saída [classe, lexema]:
   "PALAVRA_RESERVADA", "IDENTIFICADOR", "NUM_INTEIRO", "NUM_REAL",
   "TEXTO", "OPERADOR", "DELIMITADOR", "FIM_DE_ARQUIVO". */
const char *classe_token(TipoToken t);

#endif
