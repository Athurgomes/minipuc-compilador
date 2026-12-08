/* ============================================================
 * STUB PROVISÓRIO (Arthur). O Caio substitui este arquivo inteiro
 * pela versão real, seguindo docs_externo/01_CONTRATOS.md.
 * ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexico.h"

/* Tabela de palavras reservadas, operadores e delimitadores. */
typedef struct {
    const char *texto;
    TipoToken   tipo;
} Entrada;

static const Entrada tabela[] = {
    {"jornada", T_INICIO}, {"fimjornada", T_FIM}, {"inteiro", T_INTEIRO},
    {"real", T_REAL}, {"zoltraak", T_ESCREVA}, {"se", T_SE},
    {"entao", T_ENTAO}, {"senao", T_SENAO}, {"fimse", T_FIMSE},
    {"estude", T_ENQUANTO}, {"faca", T_FACA},
    {"fimestudo", T_FIMENQUANTO},
    {":=", T_ATRIB}, {"+", T_MAIS}, {"-", T_MENOS}, {"*", T_MULT},
    {"/", T_DIV}, {"<", T_MENOR}, {">", T_MAIOR}, {"<=", T_MENOR_IGUAL},
    {">=", T_MAIOR_IGUAL}, {"=", T_IGUAL}, {"<>", T_DIFERENTE},
    {";", T_PONTO_VIRGULA}, {"(", T_ABRE_PAR}, {")", T_FECHA_PAR}
};

#define QTD_TABELA ((int)(sizeof tabela / sizeof tabela[0]))

const char *classe_token(TipoToken t)
{
    if (t <= T_FIMENQUANTO)       return "PALAVRA_RESERVADA";
    if (t == T_ID)                return "IDENTIFICADOR";
    if (t == T_NUM_INT)           return "NUM_INTEIRO";
    if (t == T_NUM_REAL)          return "NUM_REAL";
    if (t == T_TEXTO)             return "TEXTO";
    if (t <= T_DIFERENTE)         return "OPERADOR";
    if (t <= T_FECHA_PAR)         return "DELIMITADOR";
    return "FIM_DE_ARQUIVO";
}

/* Descobre o tipo de uma palavra solta (sem aspas). */
static TipoToken classificar(const char *palavra)
{
    int i;
    for (i = 0; i < QTD_TABELA; i++)
        if (strcmp(palavra, tabela[i].texto) == 0)
            return tabela[i].tipo;

    if (isdigit((unsigned char)palavra[0]))
        return strchr(palavra, '.') != NULL ? T_NUM_REAL : T_NUM_INT;

    return T_ID;
}

/* Acrescenta um token na lista, aumentando o vetor quando enche. */
static void adicionar(ListaTokens *l, int *cap, TipoToken tipo,
                      const char *lexema, int linha)
{
    Token *t;

    if (l->qtd == *cap) {
        *cap *= 2;
        l->v = realloc(l->v, *cap * sizeof(Token));
        if (l->v == NULL) {
            printf("Erro: memória insuficiente\n");
            exit(1);
        }
    }
    t = &l->v[l->qtd++];
    t->tipo = tipo;
    strncpy(t->lexema, lexema, MAX_LEXEMA - 1);
    t->lexema[MAX_LEXEMA - 1] = '\0';
    t->linha = linha;
}

int analisar_lexico(const LinhaLimpa *linhas, int n, ListaTokens *saida)
{
    int cap = 64;
    int i;

    saida->v = malloc(cap * sizeof(Token));
    saida->qtd = 0;
    if (saida->v == NULL) {
        printf("Erro: memória insuficiente\n");
        exit(1);
    }

    for (i = 0; i < n; i++) {
        const char *p = linhas[i].texto;
        int linha = linhas[i].linha_original;

        while (*p != '\0') {
            char palavra[MAX_TAM_LINHA];
            int tam = 0;
            TipoToken tipo;

            if (*p == ' ' || *p == '\t') {
                p++;
                continue;
            }

            if (*p == '"') {
                /* texto: vai até a próxima aspa (ou até o fim da linha) */
                p++;
                while (*p != '\0' && *p != '"')
                    palavra[tam++] = *p++;
                if (*p == '"')
                    p++;
                tipo = T_TEXTO;
            } else {
                while (*p != '\0' && *p != ' ' && *p != '\t')
                    palavra[tam++] = *p++;
                palavra[tam] = '\0';
                tipo = classificar(palavra);
            }
            palavra[tam] = '\0';

            adicionar(saida, &cap, tipo, palavra, linha);
            printf("%4d: [%s, %s]\n", linha, classe_token(tipo),
                   saida->v[saida->qtd - 1].lexema);
        }
    }

    /* T_EOF com a linha do último token real (ou 1 se não houver) */
    adicionar(saida, &cap, T_EOF, "",
              saida->qtd > 0 ? saida->v[saida->qtd - 1].linha : 1);
    return 0;
}
