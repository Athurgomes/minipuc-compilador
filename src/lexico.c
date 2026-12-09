#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexico.h"

/* Fase 2: análise léxica.
   Percorre cada linha limpa caractere por caractere. O primeiro caractere
   de cada token decide o que vem (letra, dígito, aspas, operador...).
   Ao achar um erro, imprime, conta e continua, para listar todos os erros. */

/* Tabela de palavras reservadas (tema Frieren). */
typedef struct {
    const char *texto;
    TipoToken   tipo;
} Reservada;

static const Reservada reservadas[] = {
    {"jornada", T_INICIO}, {"fimjornada", T_FIM}, {"inteiro", T_INTEIRO},
    {"real", T_REAL}, {"zoltraak", T_ESCREVA}, {"se", T_SE},
    {"entao", T_ENTAO}, {"senao", T_SENAO}, {"fimse", T_FIMSE},
    {"estude", T_ENQUANTO}, {"faca", T_FACA}, {"fimestudo", T_FIMENQUANTO}
};

#define QTD_RESERVADAS ((int)(sizeof reservadas / sizeof reservadas[0]))

static ListaTokens *lista;  /* lista que está sendo montada */
static int cap;             /* espaço alocado em lista->v */
static int erros;           /* quantidade de erros léxicos */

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

/* Palavra reservada ou identificador. */
static TipoToken palavra_reservada(const char *palavra)
{
    int i;
    for (i = 0; i < QTD_RESERVADAS; i++)
        if (strcmp(palavra, reservadas[i].texto) == 0)
            return reservadas[i].tipo;
    return T_ID;
}

/* Guarda o token na lista (o vetor cresce quando enche) e imprime.
   `tam` é o tamanho do lexema em `ini`; acima de 127, ele é cortado. */
static void adicionar(TipoToken tipo, const char *ini, int tam, int linha)
{
    Token *t;

    if (lista->qtd == cap) {
        cap *= 2;
        lista->v = realloc(lista->v, cap * sizeof(Token));
        if (lista->v == NULL) {
            printf("Erro: memória insuficiente\n");
            exit(1);
        }
    }
    if (tam > MAX_LEXEMA - 1)
        tam = MAX_LEXEMA - 1;

    t = &lista->v[lista->qtd++];
    t->tipo = tipo;
    memcpy(t->lexema, ini, tam);
    t->lexema[tam] = '\0';
    t->linha = linha;

    if (tipo != T_EOF)
        printf("%4d: [%s, %s]\n", linha, classe_token(tipo), t->lexema);
}

/* Erro com um trecho do código entre aspas simples na mensagem:
   "Erro léxico na linha N: <antes> '<trecho>'<depois>" */
static void erro_trecho(int linha, const char *antes, const char *ini,
                        int tam, const char *depois)
{
    printf("Erro léxico na linha %d: %s '%.*s'%s\n",
           linha, antes, tam, ini, depois);
    erros++;
}

/* Lê um token que começa em `p` e devolve onde ele termina. */
static const char *ler_token(const char *p, int linha)
{
    const char *ini = p;

    /* palavra reservada ou identificador: letra ou _, depois letras,
       dígitos ou _ */
    if (isalpha((unsigned char)*p) || *p == '_') {
        char palavra[MAX_TAM_LINHA];
        int tam;

        while (isalnum((unsigned char)*p) || *p == '_')
            p++;
        tam = (int)(p - ini);
        memcpy(palavra, ini, tam);
        palavra[tam] = '\0';
        adicionar(palavra_reservada(palavra), ini, tam, linha);
        return p;
    }

    /* número: dígitos, e se vier '.', pelo menos um dígito depois */
    if (isdigit((unsigned char)*p)) {
        TipoToken tipo = T_NUM_INT;

        while (isdigit((unsigned char)*p))
            p++;
        if (*p == '.') {
            p++;
            if (!isdigit((unsigned char)*p)) {          /* ex.: 3. */
                erro_trecho(linha, "número mal formado", ini, (int)(p - ini), "");
                return p;
            }
            while (isdigit((unsigned char)*p))
                p++;
            tipo = T_NUM_REAL;
        }
        if (isalpha((unsigned char)*p) || *p == '_') {   /* ex.: 1c */
            while (isalnum((unsigned char)*p) || *p == '_')
                p++;
            erro_trecho(linha, "número mal formado", ini, (int)(p - ini), "");
            return p;
        }
        adicionar(tipo, ini, (int)(p - ini), linha);
        return p;
    }

    /* texto: tudo até a próxima aspa, inclusive acentos.
       O lexema guardado fica sem as aspas. */
    if (*p == '"') {
        p++;
        while (*p != '\0' && *p != '"')
            p++;
        if (*p == '\0') {
            printf("Erro léxico na linha %d: texto sem fechar aspas\n", linha);
            erros++;
            return p;
        }
        adicionar(T_TEXTO, ini + 1, (int)(p - ini - 1), linha);
        return p + 1;
    }

    /* operadores de dois caracteres (e o ':' sozinho, que é erro) */
    if (*p == ':') {
        if (p[1] == '=') {
            adicionar(T_ATRIB, p, 2, linha);
            return p + 2;
        }
        printf("Erro léxico na linha %d: ':' sozinho (use ':=')\n", linha);
        erros++;
        return p + 1;
    }
    if (*p == '<') {
        if (p[1] == '=') {
            adicionar(T_MENOR_IGUAL, p, 2, linha);
            return p + 2;
        }
        if (p[1] == '>') {
            adicionar(T_DIFERENTE, p, 2, linha);
            return p + 2;
        }
        adicionar(T_MENOR, p, 1, linha);
        return p + 1;
    }
    if (*p == '>') {
        if (p[1] == '=') {
            adicionar(T_MAIOR_IGUAL, p, 2, linha);
            return p + 2;
        }
        adicionar(T_MAIOR, p, 1, linha);
        return p + 1;
    }

    /* operadores e delimitadores de um caractere */
    switch (*p) {
    case '+': adicionar(T_MAIS, p, 1, linha);          return p + 1;
    case '-': adicionar(T_MENOS, p, 1, linha);         return p + 1;
    case '*': adicionar(T_MULT, p, 1, linha);          return p + 1;
    case '/': adicionar(T_DIV, p, 1, linha);           return p + 1;
    case '=': adicionar(T_IGUAL, p, 1, linha);         return p + 1;
    case ';': adicionar(T_PONTO_VIRGULA, p, 1, linha); return p + 1;
    case '(': adicionar(T_ABRE_PAR, p, 1, linha);      return p + 1;
    case ')': adicionar(T_FECHA_PAR, p, 1, linha);     return p + 1;
    default:  break;
    }

    /* qualquer outro caractere é inválido. Um caractere acentuado em UTF-8
       ocupa mais de um byte (õ são 2): os bytes de continuação são os que
       têm (c & 0xC0) == 0x80, e todos entram na mensagem. */
    p++;
    while (((unsigned char)*p & 0xC0) == 0x80)
        p++;
    erro_trecho(linha, "caractere", ini, (int)(p - ini), " inválido");
    return p;
}

int analisar_lexico(const LinhaLimpa *linhas, int n, ListaTokens *saida)
{
    int i;

    lista = saida;
    cap = 64;
    erros = 0;
    lista->qtd = 0;
    lista->v = malloc(cap * sizeof(Token));
    if (lista->v == NULL) {
        printf("Erro: memória insuficiente\n");
        exit(1);
    }

    for (i = 0; i < n; i++) {
        const char *p = linhas[i].texto;

        while (*p != '\0') {
            if (*p == ' ' || *p == '\t')
                p++;
            else
                p = ler_token(p, linhas[i].linha_original);
        }
    }

    /* T_EOF com a linha do último token real (ou 1 se não houver).
       Ele não é impresso: existe só para o sintático. */
    adicionar(T_EOF, "", 0,
              lista->qtd > 0 ? lista->v[lista->qtd - 1].linha : 1);
    return erros;
}
