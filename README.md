# MiniPUC

Interpretador, escrito em C, de uma linguagem de ensino em português para programas curtos de cálculo (médias, contas e laços simples). Trabalho Final de Compiladores, curso de Ciência da Computação da PUC Goiás.

- **Professor:** Fernando Gonçalves Abadia
- **Autores:** Caio Varandas do Carmo e Arthur Oliveira Gomes

## A linguagem

Os arquivos têm extensão `.cmp`. Os comentários são escritos entre `//`, como nos passos mostrados em aula.

| Comando | Forma | Exemplo |
|---------|-------|---------|
| Programa | `jornada … fimjornada` | `jornada` … `fimjornada` |
| Declaração | `inteiro x;` / `real y;` | `real media;` |
| Atribuição | `x := expressão;` | `media := (n1 + n2) / 2;` |
| Saída | `zoltraak expressão;` ou `zoltraak "texto";` | `zoltraak "Aprovado";` |
| Decisão | `se cond entao … senao … fimse` (o `senao` é opcional) | `se media >= 6 entao …` |
| Repetição | `estude cond faca … fimestudo` | `estude i <= 10 faca …` |

As palavras reservadas foram inspiradas no anime *Frieren e a Jornada para o Além*.

Exemplo, o arquivo `testes/validos/04_fatorial.cmp`:

```
jornada
inteiro n ;
inteiro f ;
inteiro i ;
n := 5 ;
f := 1 ;
i := 1 ;
estude i <= n faca
f := f * i ;
se i = n entao
zoltraak "Fatorial:" ;
zoltraak f ;
senao
zoltraak i ;
fimse
i := i + 1 ;
fimestudo
fimjornada
```

Saída ao executar:

```
1
2
3
4
Fatorial:
120
```

## Como o programa funciona

Ao executar `minipuc.exe arquivo.cmp`, o programa mostra cada fase na tela, uma depois da outra:

1. **Pré-processamento** (`preprocessador.c`): lê o arquivo, remove comentários e espaços sobrando, preservando o número original de cada linha.
2. **Análise léxica** (`lexico.c`): separa o código em tokens `[classe, lexema]` e detecta caracteres inválidos.
3. **Análise sintática** (`sintatico.c`): monta a árvore sintática a partir dos tokens e aponta erros de sintaxe.
4. **Análise semântica** (`semantico.c`): confere a árvore com a tabela de símbolos.
5. **Execução** (`interpretador.c`): percorre a árvore e executa o programa, mostrando a saída.

Se uma fase encontra erro, ela mostra a mensagem com a linha e o programa para ali.

## Como compilar

É preciso ter o gcc (MinGW) no PATH do Windows. Na raiz do projeto:

```
compilar.bat
```

O script executa `gcc -std=c99 -Wall -Wextra -pedantic -o minipuc.exe src\*.c` e gera o `minipuc.exe`.

## Como executar

```
.\minipuc.exe testes\validos\04_fatorial.cmp
```

No PowerShell, o `.\` no começo é obrigatório. O programa termina com um código de saída que indica o resultado:

| Código | Significado |
|--------|-------------|
| 0 | programa executado sem erros |
| 1 | não foi possível abrir o arquivo |
| 2 | erro léxico |
| 3 | erro sintático |
| 4 | erro semântico |
| 5 | erro de execução (por exemplo, divisão por zero) |

## Como rodar os testes

Com o `minipuc.exe` gerado, na raiz do projeto:

```
.\rodar_testes.bat
```

O script executa cada `.cmp` das pastas de `testes/` e compara o código de saída com o esperado da pasta:

| Pasta | Código esperado |
|-------|-----------------|
| `testes/validos/` | 0 |
| `testes/erros_lexicos/` | 2 |
| `testes/erros_sintaticos/` | 3 |
| `testes/erros_semanticos/` | 4 |
| `testes/erros_execucao/` | 5 |

Resultado da execução dos 15 testes:

![Resultado de rodar_testes.bat](docs_externo/prints/testes/rodar_testes_completo.png)

## Estrutura do repositório

```
.
├── src/                    código em C (uma fase por arquivo, e main.c)
├── testes/                 programas .cmp separados pelo resultado esperado
├── docs_externo/           contratos, guias, gramática, prints e relatório
├── compilar.bat            gera o minipuc.exe
└── rodar_testes.bat        roda os testes e confere os códigos de saída
```

## Documentação

Comece por `docs_externo/00_LEIA_PRIMEIRO.md`.

| Arquivo | Para que serve |
|---------|----------------|
| `00_LEIA_PRIMEIRO.md` | Visão geral, ordem de leitura e mapa dos arquivos (comece aqui) |
| `01_CONTRATOS.md` | Interface de cada fase, formatos de saída e códigos de saída |
| `02_PARTE_ARTHUR.md` | O que o Arthur implementou, incluindo os stubs das fases do Caio |
| `03_PARTE_CAIO.md` | O que o Caio implementa sobre o que o Arthur deixou |
| `04_TESTES.md` | Os testes da pasta `testes/`, o que cada um contém e a saída esperada |
| `05_PASSAGEM_ARTHUR_PARA_CAIO.md` | Relatório de passagem do Arthur para o Caio |
| `GUIA_ESTUDO_ARTHUR.md` | Guia de estudo do analisador sintático e do interpretador |
| `GRAMATICA.md` | Gramática livre de contexto, FIRST/FOLLOW e tabela LL(1) |
| `ROTEIRO_DA_DUPLA.md` | Roteiro do trabalho: requisitos, linguagem e arquitetura |
| `prints/` | Capturas de tela da execução, separadas por fase |
| `ferramentas/print_terminal.py` | Gera um PNG com aparência de terminal a partir da saída de um comando |
| `relatorio/` | Relatório no padrão ABNT: `relatorio.html` e `gerar_pdf.bat`, que gera `Relatorio_MiniPUC.pdf` |

## Estado atual

- As 5 fases estão implementadas: pré-processamento, léxica e semântica (Caio); sintática e execução (Arthur).
- Os 15 testes estão criados, e todos passam (`Total: 15 OK, 0 FALHOU`).
- O relatório ABNT está completo em `docs_externo/relatorio/Relatorio_MiniPUC.pdf`; falta só o link do vídeo (seção 10).
