# MiniPUC

Interpretador, escrito em C, de uma linguagem de ensino em português para programas curtos de cálculo (médias, contas e laços simples). Trabalho Final de Compiladores da PUC Goiás.

Autores: Caio Varandas do Carmo e Arthur Oliveira Gomes

## Como compilar

É preciso ter o gcc (MinGW) no PATH do Windows. Na raiz do projeto:

```
compilar.bat
```

Isso gera o `minipuc.exe`.

## Como executar

```
.\minipuc.exe testes\validos\04_fatorial.cmp
```

O programa mostra cada fase (pré-processamento, léxica, sintática, semântica e execução). Se houver erro, ele para na fase com erro e sai com um código (ver `docs_externo/01_CONTRATOS.md`, seção 6).

## Como rodar os testes

```
.\rodar_testes.bat
```

Roda os programas de `testes/` e confere o código de saída de cada um.

## Estrutura

- `src/`: código em C, uma fase por arquivo (`preprocessador`, `lexico`, `sintatico`, `semantico`, `interpretador`) e `main.c`.
- `testes/`: programas `.cmp` separados pelo resultado esperado (`validos`, `erros_lexicos`, `erros_sintaticos`, `erros_semanticos`, `erros_execucao`).
- `docs_externo/`: contratos entre as fases, guias, gramática e relatório.

## Documentação

Comece por `docs_externo/00_LEIA_PRIMEIRO.md`. O relatório no padrão ABNT está em `docs_externo/relatorio/`.

Estado: fases 3 (sintática) e 5 (execução) prontas; fases 1, 2 e 4 ainda provisórias (ver `docs_externo`).
