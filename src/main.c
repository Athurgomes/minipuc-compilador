#include <stdio.h>
#include "preprocessador.h"
#include "lexico.h"
#include "sintatico.h"
#include "semantico.h"
#include "interpretador.h"

#ifdef _WIN32
#include <windows.h>
#endif

/* Códigos de saída: 0 ok, 1 arquivo, 2 léxico, 3 sintático,
   4 semântico, 5 execução. Para na primeira fase com erro. */
int main(int argc, char *argv[])
{
    static LinhaLimpa linhas[MAX_LINHAS];
    ListaTokens tokens;
    No *arvore;
    int n;

#ifdef _WIN32
    SetConsoleOutputCP(65001);  /* acentos corretos no console */
#endif

    if (argc < 2) {
        printf("Uso: minipuc <arquivo.cmp>\n");
        return 1;
    }

    printf("=== 1. PRÉ-PROCESSAMENTO ===\n");
    n = preprocessar(argv[1], linhas, MAX_LINHAS);
    if (n < 0)
        return 1;

    printf("=== 2. ANÁLISE LÉXICA ===\n");
    if (analisar_lexico(linhas, n, &tokens) > 0)
        return 2;

    printf("=== 3. ANÁLISE SINTÁTICA ===\n");
    arvore = analisar_sintatico(&tokens);
    if (arvore == NULL)
        return 3;
    imprimir_arvore(arvore);

    printf("=== 4. ANÁLISE SEMÂNTICA ===\n");
    if (analisar_semantica(arvore) > 0)
        return 4;

    printf("=== 5. EXECUÇÃO ===\n");
    if (executar(arvore) != 0)
        return 5;

    return 0;
}
