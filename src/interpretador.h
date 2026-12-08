/* interpretador.h */
#ifndef INTERPRETADOR_H
#define INTERPRETADOR_H
#include "ast.h"

/* Executa o programa. Retorna 0 se terminou bem,
   1 se houve erro de execução (já impresso). */
int executar(const No *programa);

#endif
