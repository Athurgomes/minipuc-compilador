#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sintatico.h"

/* Descida recursiva LL(1): uma função para cada não-terminal da GLC.
   O token atual (lookahead) decide qual produção usar, sem retrocesso.
   Para no primeiro erro: a flag `erro` liga e todas as funções passam a
   devolver NULL até chegar em analisar_sintatico. */

static const ListaTokens *lista;  /* tokens recebidos do léxico */
static int pos;                   /* posição do token atual */
static int erro;                  /* 1 depois do primeiro erro */

/* Declarações adiantadas (as funções se chamam em círculo). */
static No *cmds(void);
static No *cmd(void);
static No *expr(void);
static No *expr_linha(No *esq);
static No *termo(void);
static No *termo_linha(No *esq);
static No *fator(void);

/* ---------- apoio ---------- */

static const Token *atual(void)
{
    return &lista->v[pos];
}

/* Avança um token. O T_EOF é o último e nunca é ultrapassado. */
static void avancar(void)
{
    if (atual()->tipo != T_EOF)
        pos++;
}

/* Texto de palavras reservadas, operadores e delimitadores. */
static const char *simbolo(TipoToken t)
{
    switch (t) {
    case T_INICIO:        return "jornada";
    case T_FIM:           return "fimjornada";
    case T_INTEIRO:       return "inteiro";
    case T_REAL:          return "real";
    case T_ESCREVA:       return "zoltraak";
    case T_SE:            return "se";
    case T_ENTAO:         return "entao";
    case T_SENAO:         return "senao";
    case T_FIMSE:         return "fimse";
    case T_ENQUANTO:      return "estude";
    case T_FACA:          return "faca";
    case T_FIMENQUANTO:   return "fimestudo";
    case T_ATRIB:         return ":=";
    case T_MAIS:          return "+";
    case T_MENOS:         return "-";
    case T_MULT:          return "*";
    case T_DIV:           return "/";
    case T_MENOR:         return "<";
    case T_MAIOR:         return ">";
    case T_MENOR_IGUAL:   return "<=";
    case T_MAIOR_IGUAL:   return ">=";
    case T_IGUAL:         return "=";
    case T_DIFERENTE:     return "<>";
    case T_PONTO_VIRGULA: return ";";
    case T_ABRE_PAR:      return "(";
    case T_FECHA_PAR:     return ")";
    default:              return "?";
    }
}

/* Como o token esperado aparece na mensagem de erro. */
static const char *descricao(TipoToken t)
{
    static char buf[32];

    if (t == T_ID)
        return "um identificador";
    if (t == T_EOF)
        return "o fim do arquivo";
    sprintf(buf, "'%s'", simbolo(t));
    return buf;
}

/* Imprime o erro sintático na linha do token encontrado e liga a flag.
   Só o primeiro erro é impresso. */
static void erro_sintatico(const char *esperado)
{
    const Token *t = atual();

    if (erro)
        return;
    erro = 1;
    printf("Erro sintático na linha %d: esperado %s, mas ", t->linha, esperado);
    if (t->tipo == T_EOF)
        printf("o arquivo terminou\n");
    else
        printf("foi encontrado '%s'\n", t->lexema);
}

/* Consome o token esperado; se for outro, é erro. */
static void casar(TipoToken esperado)
{
    if (erro)
        return;
    if (atual()->tipo == esperado)
        avancar();
    else
        erro_sintatico(descricao(esperado));
}

static No *novo_no(TipoNo tipo, int linha)
{
    No *n = calloc(1, sizeof(No));

    if (n == NULL) {
        printf("Erro: memória insuficiente\n");
        exit(1);
    }
    n->tipo = tipo;
    n->linha = linha;
    return n;
}

static void copiar_nome(No *n, const char *texto)
{
    strncpy(n->nome, texto, MAX_LEXEMA - 1);
    n->nome[MAX_LEXEMA - 1] = '\0';
}

/* ---------- comandos ---------- */

/* decl → tipo id ;      (tipo → inteiro | real) */
static No *decl(void)
{
    No *n = novo_no(N_DECL, atual()->linha);

    n->op = atual()->tipo;      /* cmd só chega aqui com inteiro ou real */
    avancar();
    if (atual()->tipo == T_ID)
        copiar_nome(n, atual()->lexema);
    casar(T_ID);
    casar(T_PONTO_VIRGULA);
    return erro ? NULL : n;
}

/* atrib → id := expr ; */
static No *atrib(void)
{
    No *n = novo_no(N_ATRIB, atual()->linha);

    copiar_nome(n, atual()->lexema);
    casar(T_ID);
    casar(T_ATRIB);
    n->a = expr();
    if (erro)
        return NULL;
    casar(T_PONTO_VIRGULA);
    return erro ? NULL : n;
}

/* escrita → zoltraak arg ;      (arg → texto | expr) */
static No *escrita(void)
{
    No *n = novo_no(N_ESCREVA, atual()->linha);

    casar(T_ESCREVA);
    if (atual()->tipo == T_TEXTO) {
        n->a = novo_no(N_TEXTO, atual()->linha);
        copiar_nome(n->a, atual()->lexema);
        avancar();
    } else {
        n->a = expr();
        if (erro)
            return NULL;
    }
    casar(T_PONTO_VIRGULA);
    return erro ? NULL : n;
}

/* rel → expr oprel expr      (oprel → < | > | <= | >= | = | <>) */
static No *rel(void)
{
    No *esq, *n;
    TipoToken t;

    esq = expr();
    if (erro)
        return NULL;

    t = atual()->tipo;
    if (t != T_MENOR && t != T_MAIOR && t != T_MENOR_IGUAL &&
        t != T_MAIOR_IGUAL && t != T_IGUAL && t != T_DIFERENTE) {
        erro_sintatico("um operador relacional");
        return NULL;
    }
    n = novo_no(N_BINOP, atual()->linha);
    n->op = t;
    avancar();
    n->a = esq;
    n->b = expr();
    return erro ? NULL : n;
}

/* cond → se rel entao cmds senao_opc fimse
   senao_opc → senao cmds | ε */
static No *cond(void)
{
    No *n = novo_no(N_SE, atual()->linha);

    casar(T_SE);
    n->a = rel();
    if (erro)
        return NULL;
    casar(T_ENTAO);
    n->b = cmds();
    if (erro)
        return NULL;
    if (atual()->tipo == T_SENAO) {
        avancar();
        n->c = cmds();
        if (erro)
            return NULL;
    }
    casar(T_FIMSE);
    return erro ? NULL : n;
}

/* laco → estude rel faca cmds fimestudo */
static No *laco(void)
{
    No *n = novo_no(N_ENQUANTO, atual()->linha);

    casar(T_ENQUANTO);
    n->a = rel();
    if (erro)
        return NULL;
    casar(T_FACA);
    n->b = cmds();
    if (erro)
        return NULL;
    casar(T_FIMENQUANTO);
    return erro ? NULL : n;
}

/* cmd → decl | atrib | escrita | cond | laco
   O primeiro token escolhe a produção. */
static No *cmd(void)
{
    switch (atual()->tipo) {
    case T_INTEIRO:
    case T_REAL:      return decl();
    case T_ID:        return atrib();
    case T_ESCREVA:   return escrita();
    case T_SE:        return cond();
    case T_ENQUANTO:  return laco();
    default:
        erro_sintatico("um comando");
        return NULL;
    }
}

/* cmds → cmd cmds | ε
   Vira ε quando o token está no FOLLOW: fimjornada, senao, fimse, fimestudo, EOF. */
static No *cmds(void)
{
    No *primeiro;

    switch (atual()->tipo) {
    case T_FIM:
    case T_SENAO:
    case T_FIMSE:
    case T_FIMENQUANTO:
    case T_EOF:
        return NULL;
    default:
        break;
    }

    primeiro = cmd();
    if (erro)
        return NULL;
    primeiro->prox = cmds();    /* o resto da lista, ligado por prox */
    return erro ? NULL : primeiro;
}

/* programa → jornada cmds fimjornada
   Depois de fimjornada, só pode vir o fim do arquivo. */
static No *programa(void)
{
    No *n = novo_no(N_PROGRAMA, atual()->linha);

    casar(T_INICIO);
    n->a = cmds();
    if (erro)
        return NULL;
    casar(T_FIM);
    casar(T_EOF);
    return erro ? NULL : n;
}

/* ---------- expressões ---------- */

/* expr → termo expr' */
static No *expr(void)
{
    No *esq = termo();

    if (erro)
        return NULL;
    return expr_linha(esq);
}

/* expr' → + termo expr' | - termo expr' | ε
   Recebe o que já foi lido à esquerda; assim a árvore fica associativa à
   esquerda: a - b - c = (a - b) - c. */
static No *expr_linha(No *esq)
{
    No *n;

    if (atual()->tipo != T_MAIS && atual()->tipo != T_MENOS)
        return esq;             /* ε */

    n = novo_no(N_BINOP, atual()->linha);
    n->op = atual()->tipo;
    avancar();
    n->a = esq;
    n->b = termo();
    if (erro)
        return NULL;
    return expr_linha(n);
}

/* termo → fator termo' */
static No *termo(void)
{
    No *esq = fator();

    if (erro)
        return NULL;
    return termo_linha(esq);
}

/* termo' → * fator termo' | / fator termo' | ε   (igual a expr') */
static No *termo_linha(No *esq)
{
    No *n;

    if (atual()->tipo != T_MULT && atual()->tipo != T_DIV)
        return esq;             /* ε */

    n = novo_no(N_BINOP, atual()->linha);
    n->op = atual()->tipo;
    avancar();
    n->a = esq;
    n->b = fator();
    if (erro)
        return NULL;
    return termo_linha(n);
}

/* fator → num_int | num_real | id | ( expr ) | - fator */
static No *fator(void)
{
    No *n;

    switch (atual()->tipo) {
    case T_NUM_INT:
    case T_NUM_REAL:
        n = novo_no(atual()->tipo == T_NUM_INT ? N_NUM_INT : N_NUM_REAL,
                    atual()->linha);
        n->valor = atof(atual()->lexema);
        avancar();
        return n;
    case T_ID:
        n = novo_no(N_ID, atual()->linha);
        copiar_nome(n, atual()->lexema);
        avancar();
        return n;
    case T_ABRE_PAR:
        avancar();
        n = expr();
        if (erro)
            return NULL;
        casar(T_FECHA_PAR);
        return erro ? NULL : n;     /* os parênteses não geram nó */
    case T_MENOS:
        n = novo_no(N_MENOS_UNARIO, atual()->linha);
        avancar();
        n->a = fator();
        return erro ? NULL : n;
    default:
        erro_sintatico("uma expressão");
        return NULL;
    }
}

No *analisar_sintatico(const ListaTokens *tokens)
{
    No *raiz;

    lista = tokens;
    pos = 0;
    erro = 0;
    raiz = programa();
    return erro ? NULL : raiz;
}

/* ---------- impressão da árvore ---------- */

static void imprimir_no(const No *n, int nivel);

static void indentar(int nivel)
{
    int i;

    for (i = 0; i < nivel; i++)
        printf("  ");
}

/* Imprime uma lista de comandos (ligada por prox) no mesmo nível. */
static void imprimir_lista(const No *n, int nivel)
{
    for (; n != NULL; n = n->prox)
        imprimir_no(n, nivel);
}

/* Imprime um rótulo de bloco (ENTAO, SENAO, FACA). */
static void imprimir_rotulo(const char *rotulo, int nivel)
{
    indentar(nivel);
    printf("%s\n", rotulo);
}

static void imprimir_no(const No *n, int nivel)
{
    indentar(nivel);
    switch (n->tipo) {
    case N_PROGRAMA:
        printf("PROGRAMA\n");
        imprimir_lista(n->a, nivel + 1);
        break;
    case N_DECL:
        printf("DECL %s %s\n", n->op == T_REAL ? "real" : "inteiro", n->nome);
        break;
    case N_ATRIB:
        printf("ATRIB %s\n", n->nome);
        imprimir_no(n->a, nivel + 1);
        break;
    case N_ESCREVA:
        printf("ESCREVA\n");
        imprimir_no(n->a, nivel + 1);
        break;
    case N_SE:
        printf("SE\n");
        imprimir_no(n->a, nivel + 1);
        imprimir_rotulo("ENTAO", nivel + 1);
        imprimir_lista(n->b, nivel + 2);
        if (n->c != NULL) {
            imprimir_rotulo("SENAO", nivel + 1);
            imprimir_lista(n->c, nivel + 2);
        }
        break;
    case N_ENQUANTO:
        printf("ENQUANTO\n");
        imprimir_no(n->a, nivel + 1);
        imprimir_rotulo("FACA", nivel + 1);
        imprimir_lista(n->b, nivel + 2);
        break;
    case N_BINOP:
        printf("BINOP %s\n", simbolo(n->op));
        imprimir_no(n->a, nivel + 1);
        imprimir_no(n->b, nivel + 1);
        break;
    case N_MENOS_UNARIO:
        printf("MENOS_UNARIO\n");
        imprimir_no(n->a, nivel + 1);
        break;
    case N_NUM_INT:
        printf("NUM_INT %.0f\n", n->valor);
        break;
    case N_NUM_REAL:
        /* %g mostraria 2.0 como "2", igual a um inteiro; força o ".0" */
        if (n->valor == (long)n->valor)
            printf("NUM_REAL %.1f\n", n->valor);
        else
            printf("NUM_REAL %g\n", n->valor);
        break;
    case N_ID:
        printf("ID %s\n", n->nome);
        break;
    case N_TEXTO:
        printf("TEXTO \"%s\"\n", n->nome);
        break;
    }
}

void imprimir_arvore(const No *raiz)
{
    if (raiz != NULL)
        imprimir_no(raiz, 0);
}
