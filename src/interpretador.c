#include <stdio.h>
#include <string.h>
#include "interpretador.h"

/* Tabela de variáveis do interpretador (independente da semântica). */
#define MAX_VARIAVEIS 256

typedef struct {
    char   nome[MAX_LEXEMA];
    int    eh_real;
    double valor;
} Variavel;

/* Cada valor carrega o seu tipo: é ele que decide se "/" trunca. */
typedef struct {
    int    eh_real;
    double v;
} Valor;

static Variavel variaveis[MAX_VARIAVEIS];
static int      qtd_variaveis;
static int      houve_erro;   /* vira 1 no primeiro erro de execução */

static int buscar(const char *nome)
{
    int i;
    for (i = 0; i < qtd_variaveis; i++)
        if (strcmp(variaveis[i].nome, nome) == 0)
            return i;
    return -1;
}

static void erro(int linha, const char *msg)
{
    printf("Erro de execução na linha %d: %s\n", linha, msg);
    houve_erro = 1;
}

/* Parte decimal descartada, como a divisão inteira de C. */
static double truncar(double x)
{
    return (double)(long long)x;
}

static Valor avaliar(const No *e);

static Valor comparar(const No *e, Valor x, Valor y)
{
    Valor r;
    r.eh_real = 0;
    switch (e->op) {
    case T_MENOR:       r.v = x.v <  y.v; break;
    case T_MAIOR:       r.v = x.v >  y.v; break;
    case T_MENOR_IGUAL: r.v = x.v <= y.v; break;
    case T_MAIOR_IGUAL: r.v = x.v >= y.v; break;
    case T_IGUAL:       r.v = x.v == y.v; break;
    default:            r.v = x.v != y.v; break;  /* T_DIFERENTE */
    }
    return r;
}

static Valor operar(const No *e, Valor x, Valor y)
{
    Valor r;
    r.eh_real = x.eh_real || y.eh_real;
    r.v = 0;
    switch (e->op) {
    case T_MAIS: r.v = x.v + y.v; break;
    case T_MENOS: r.v = x.v - y.v; break;
    case T_MULT: r.v = x.v * y.v; break;
    default:  /* T_DIV */
        if (y.v == 0) {
            erro(e->linha, "divisão por zero");
            break;
        }
        r.v = x.v / y.v;
        if (!r.eh_real)
            r.v = truncar(r.v);
        break;
    }
    return r;
}

static Valor avaliar(const No *e)
{
    Valor r, x, y;
    int i;

    r.eh_real = 0;
    r.v = 0;
    switch (e->tipo) {
    case N_NUM_INT:
        r.v = e->valor;
        break;
    case N_NUM_REAL:
        r.eh_real = 1;
        r.v = e->valor;
        break;
    case N_ID:
        i = buscar(e->nome);
        if (i >= 0) {
            r.eh_real = variaveis[i].eh_real;
            r.v = variaveis[i].valor;
        }
        break;
    case N_MENOS_UNARIO:
        x = avaliar(e->a);
        r.eh_real = x.eh_real;
        r.v = -x.v;
        break;
    case N_BINOP:
        x = avaliar(e->a);
        if (houve_erro)
            return r;
        y = avaliar(e->b);
        if (houve_erro)
            return r;
        if (e->op >= T_MENOR && e->op <= T_DIFERENTE)
            return comparar(e, x, y);
        return operar(e, x, y);
    default:
        break;
    }
    return r;
}

/* Inteiro sem casas; real com %g, acrescentando ".0" quando não há
   ponto, expoente ou inf/nan (que já têm 'e' ou 'n'). */
static void imprimir_valor(Valor x)
{
    char buf[64];

    if (!x.eh_real) {
        printf("%.0f\n", x.v + 0.0);  /* + 0.0 evita imprimir "-0" */
        return;
    }
    sprintf(buf, "%g", x.v);
    if (strchr(buf, '.') == NULL && strchr(buf, 'e') == NULL
        && strchr(buf, 'n') == NULL)
        strcat(buf, ".0");
    printf("%s\n", buf);
}

static int executar_lista(const No *c);

static void executar_decl(const No *c)
{
    if (buscar(c->nome) >= 0)
        return;  /* declaração repetida (laço): mantém o valor */
    if (qtd_variaveis >= MAX_VARIAVEIS) {
        erro(c->linha, "variáveis demais");
        return;
    }
    strcpy(variaveis[qtd_variaveis].nome, c->nome);
    variaveis[qtd_variaveis].eh_real = (c->op == T_REAL);
    variaveis[qtd_variaveis].valor = 0;
    qtd_variaveis++;
}

static void executar_atrib(const No *c)
{
    Valor x = avaliar(c->a);
    int i = buscar(c->nome);

    if (houve_erro || i < 0)
        return;
    /* inteiro -> real vira real; a semântica barra real -> inteiro */
    variaveis[i].valor = x.v;
}

static void executar_escreva(const No *c)
{
    Valor x;

    if (c->a->tipo == N_TEXTO) {
        printf("%s\n", c->a->nome);
        return;
    }
    x = avaliar(c->a);
    if (!houve_erro)
        imprimir_valor(x);
}

/* Executa os comandos ligados por prox. Retorna 1 no primeiro erro. */
static int executar_lista(const No *c)
{
    for (; c != NULL && !houve_erro; c = c->prox) {
        switch (c->tipo) {
        case N_DECL:
            executar_decl(c);
            break;
        case N_ATRIB:
            executar_atrib(c);
            break;
        case N_ESCREVA:
            executar_escreva(c);
            break;
        case N_SE:
            if (avaliar(c->a).v != 0 && !houve_erro)
                executar_lista(c->b);
            else if (!houve_erro)
                executar_lista(c->c);
            break;
        case N_ENQUANTO:
            while (!houve_erro && avaliar(c->a).v != 0 && !houve_erro)
                executar_lista(c->b);
            break;
        default:
            break;
        }
    }
    return houve_erro;
}

int executar(const No *programa)
{
    qtd_variaveis = 0;
    houve_erro = 0;
    return executar_lista(programa->a);
}
