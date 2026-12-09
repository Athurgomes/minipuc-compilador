#include <stdio.h>
#include <string.h>
#include "preprocessador.h"

/* Fase 1: pré-processamento.
   Cada linha é percorrida caractere por caractere com um "estado":
   NORMAL, dentro de TEXTO ("...") ou dentro de COMENTARIO (//...//).
   O comentário vale só até o fim da linha, então o estado volta a NORMAL
   a cada linha nova. */

enum { NORMAL, TEXTO, COMENTARIO };

/* Acrescenta um espaço na saída, só se ela não estiver vazia e o último
   caractere ainda não for espaço. Assim vários espaços viram um só e não
   sobra espaço no começo da linha. */
static void por_espaco(char *saida, int *tam)
{
    if (*tam > 0 && saida[*tam - 1] != ' ')
        saida[(*tam)++] = ' ';
}

/* Limpa `entrada` e grava o resultado em `saida`. */
static void limpar_linha(const char *entrada, char *saida)
{
    int estado = NORMAL;
    int tam = 0;
    int i = 0;

    while (entrada[i] != '\0' && tam < MAX_TAM_LINHA - 1) {
        char c = entrada[i];

        if (estado == TEXTO) {
            /* dentro do texto, tudo é copiado sem alteração */
            saida[tam++] = c;
            if (c == '"')
                estado = NORMAL;
            i++;
        } else if (estado == COMENTARIO) {
            /* ignora tudo até o // que fecha o comentário */
            if (c == '/' && entrada[i + 1] == '/') {
                estado = NORMAL;
                i += 2;
            } else {
                i++;
            }
        } else if (c == '/' && entrada[i + 1] == '/') {
            /* o comentário vira um espaço, para não colar o que estava
               antes com o que vem depois (ex.: a//x//b vira "a b") */
            por_espaco(saida, &tam);
            estado = COMENTARIO;
            i += 2;
        } else if (c == ' ' || c == '\t') {
            por_espaco(saida, &tam);
            i++;
        } else {
            if (c == '"')
                estado = TEXTO;
            saida[tam++] = c;
            i++;
        }
    }

    /* tira o espaço do fim, se tiver sobrado */
    if (tam > 0 && saida[tam - 1] == ' ')
        tam--;
    saida[tam] = '\0';
}

int preprocessar(const char *arquivo, LinhaLimpa *linhas, int max)
{
    FILE *f = fopen(arquivo, "r");
    char buf[1024];
    int numero = 0;
    int qtd = 0;

    if (f == NULL) {
        printf("Erro: não foi possível abrir o arquivo '%s'\n", arquivo);
        return -1;
    }

    while (fgets(buf, sizeof buf, f) != NULL && qtd < max) {
        char *texto = buf;

        numero++;
        buf[strcspn(buf, "\r\n")] = '\0';

        /* arquivo salvo como "UTF-8 com BOM": ignora os 3 bytes iniciais */
        if (numero == 1 && strncmp(buf, "\xEF\xBB\xBF", 3) == 0)
            texto = buf + 3;

        limpar_linha(texto, linhas[qtd].texto);
        if (linhas[qtd].texto[0] == '\0')
            continue;   /* linha vazia (ou só comentário) não entra */

        linhas[qtd].linha_original = numero;
        printf("%4d: %s\n", numero, linhas[qtd].texto);
        qtd++;
    }

    fclose(f);
    return qtd;
}
