/* ============================================================
 * STUB PROVISÓRIO (Arthur). O Caio substitui este arquivo inteiro
 * pela versão real, seguindo docs_externo/01_CONTRATOS.md.
 * ============================================================ */
#include <stdio.h>
#include <string.h>
#include "preprocessador.h"

/* Versão provisória: só tira o '\n' e pula linhas vazias.
   Não remove comentários nem junta espaços. */
int preprocessar(const char *arquivo, LinhaLimpa *linhas, int max)
{
    FILE *f = fopen(arquivo, "r");
    char buf[MAX_TAM_LINHA];
    int numero = 0;
    int qtd = 0;

    if (f == NULL) {
        printf("Erro: não foi possível abrir o arquivo '%s'\n", arquivo);
        return -1;
    }

    while (fgets(buf, sizeof buf, f) != NULL && qtd < max) {
        numero++;
        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] == '\0')
            continue;

        strcpy(linhas[qtd].texto, buf);
        linhas[qtd].linha_original = numero;
        printf("%4d: %s\n", numero, buf);
        qtd++;
    }

    fclose(f);
    return qtd;
}
