#include <stdio.h>
#include <string.h>
#include "semantico.h"

/* Fase 4: análise semântica.
   Percorre a árvore na ordem do texto com uma tabela de símbolos própria
   (nome, tipo e linha de cada variável) e confere as 3 regras:
     1. variável usada sem ter sido declarada
     2. variável declarada duas vezes
     3. valor real atribuído a uma variável inteira
   Mostra todos os erros, sem parar no primeiro. */

#define MAX_SIMBOLOS 256

typedef struct {
    char      nome[MAX_LEXEMA];
    TipoToken tipo;     /* T_INTEIRO ou T_REAL */
    int       linha;    /* onde foi declarada */
} Simbolo;

static Simbolo tabela[MAX_SIMBOLOS];
static int     qtd_simbolos;
static int     erros;

/* Posição do nome na tabela, ou -1 se não estiver lá. */
static int buscar(const char *nome)
{
    int i;
    for (i = 0; i < qtd_simbolos; i++)
        if (strcmp(tabela[i].nome, nome) == 0)
            return i;
    return -1;
}

static void inserir(const No *decl)
{
    if (qtd_simbolos >= MAX_SIMBOLOS)
        return;
    strcpy(tabela[qtd_simbolos].nome, decl->nome);
    tabela[qtd_simbolos].tipo = decl->op;
    tabela[qtd_simbolos].linha = decl->linha;
    qtd_simbolos++;
}

/* Regra 1: confere se a variável foi declarada. */
static void conferir_declarada(const char *nome, int linha)
{
    if (buscar(nome) < 0) {
        printf("Erro semântico na linha %d: variável '%s' não foi declarada\n",
               linha, nome);
        erros++;
    }
}

/* Regra 1 dentro de uma expressão: procura todos os ID dela. */
static void conferir_expr(const No *e)
{
    if (e == NULL)
        return;
    if (e->tipo == N_ID)
        conferir_declarada(e->nome, e->linha);
    conferir_expr(e->a);
    conferir_expr(e->b);
}

/* Tipo de uma expressão, calculado de baixo para cima (contrato, seção 7):
   número inteiro/real → o seu tipo; variável → o tipo declarado;
   -a → o tipo de a; a op b → inteiro só se os dois forem inteiros.
   Uma variável não declarada já gerou erro na regra 1; aqui ela conta
   como inteira, para não gerar um segundo erro por causa dela. */
static TipoToken tipo_expr(const No *e)
{
    int i;

    switch (e->tipo) {
    case N_NUM_REAL:
        return T_REAL;
    case N_ID:
        i = buscar(e->nome);
        return i >= 0 ? tabela[i].tipo : T_INTEIRO;
    case N_MENOS_UNARIO:
        return tipo_expr(e->a);
    case N_BINOP:
        if (tipo_expr(e->a) == T_REAL || tipo_expr(e->b) == T_REAL)
            return T_REAL;
        return T_INTEIRO;
    default:    /* N_NUM_INT */
        return T_INTEIRO;
    }
}

static void conferir_lista(const No *c);

static void conferir_comando(const No *c)
{
    int i;

    switch (c->tipo) {
    case N_DECL:
        i = buscar(c->nome);
        if (i >= 0) {           /* regra 2 */
            printf("Erro semântico na linha %d: variável '%s' já foi "
                   "declarada na linha %d\n", c->linha, c->nome,
                   tabela[i].linha);
            erros++;
        } else {
            inserir(c);
        }
        break;
    case N_ATRIB:
        conferir_declarada(c->nome, c->linha);
        conferir_expr(c->a);
        i = buscar(c->nome);
        if (i >= 0 && tabela[i].tipo == T_INTEIRO
            && tipo_expr(c->a) == T_REAL) {     /* regra 3 */
            printf("Erro semântico na linha %d: não é possível atribuir um "
                   "valor real à variável inteira '%s'\n", c->linha, c->nome);
            erros++;
        }
        break;
    case N_ESCREVA:
        if (c->a->tipo != N_TEXTO)
            conferir_expr(c->a);
        break;
    case N_SE:
        conferir_expr(c->a);
        conferir_lista(c->b);
        conferir_lista(c->c);
        break;
    case N_ENQUANTO:
        conferir_expr(c->a);
        conferir_lista(c->b);
        break;
    default:
        break;
    }
}

/* Confere os comandos ligados por prox, na ordem do texto. */
static void conferir_lista(const No *c)
{
    for (; c != NULL; c = c->prox)
        conferir_comando(c);
}

int analisar_semantica(const No *programa)
{
    int i;

    qtd_simbolos = 0;
    erros = 0;
    conferir_lista(programa->a);

    if (erros == 0) {
        printf("Tabela de símbolos:\n");
        printf("  %-12s%-10s%s\n", "nome", "tipo", "linha");
        for (i = 0; i < qtd_simbolos; i++)
            printf("  %-12s%-10s%d\n", tabela[i].nome,
                   tabela[i].tipo == T_REAL ? "real" : "inteiro",
                   tabela[i].linha);
    }
    return erros;
}
