#ifndef PREPROCESSADOR_H
#define PREPROCESSADOR_H

#define MAX_LINHAS     1000
#define MAX_TAM_LINHA  256

typedef struct {
    char texto[MAX_TAM_LINHA];  /* linha já limpa, sem '\n' */
    int  linha_original;        /* número da linha no arquivo (começa em 1) */
} LinhaLimpa;

/* Lê `arquivo`, limpa cada linha e guarda em `linhas` (no máximo `max`).
   Imprime as linhas limpas no formato da seção 6.
   Retorna a quantidade de linhas guardadas (>= 0),
   ou -1 se não conseguir abrir o arquivo (e imprime a mensagem de erro). */
int preprocessar(const char *arquivo, LinhaLimpa *linhas, int max);

#endif
