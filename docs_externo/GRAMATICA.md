# Gramática da linguagem MiniPUC

Este arquivo reúne a gramática livre de contexto (GLC) da MiniPUC, os conjuntos FIRST e FOLLOW, a tabela de análise LL(1) e a relação entre as produções e as funções de `src/sintatico.c`.

Os conjuntos e a tabela foram calculados à mão e conferidos com um programa auxiliar que recalcula FIRST, FOLLOW e a tabela a partir das produções, verifica se alguma célula recebe duas produções e se há recursão à esquerda. A conferência não encontrou nenhum conflito.

## 1. Convenções

- Não-terminais em minúsculas, como `cmds` e `expr'`.
- Terminais são as palavras reservadas, os operadores e os delimitadores escritos como aparecem no programa (`jornada`, `:=`, `;`), mais quatro **classes de token** do analisador léxico: `id`, `num_int`, `num_real` e `texto`.
- `ε` é a palavra vazia e `$` é o fim do arquivo (token `T_EOF`).
- O símbolo inicial é `programa`.

## 2. A gramática

```
(1)  programa  → jornada cmds fimjornada
(2)  cmds      → cmd cmds
(3)  cmds      → ε
(4)  cmd       → decl
(5)  cmd       → atrib
(6)  cmd       → escrita
(7)  cmd       → cond
(8)  cmd       → laco
(9)  decl      → tipo id ;
(10) tipo      → inteiro
(11) tipo      → real
(12) atrib     → id := expr ;
(13) escrita   → zoltraak arg ;
(14) arg       → texto
(15) arg       → expr
(16) cond      → se rel entao cmds senao_opc fimse
(17) senao_opc → senao cmds
(18) senao_opc → ε
(19) laco      → estude rel faca cmds fimestudo
(20) rel       → expr oprel expr
(21) oprel     → <
(22) oprel     → >
(23) oprel     → <=
(24) oprel     → >=
(25) oprel     → =
(26) oprel     → <>
(27) expr      → termo expr'
(28) expr'     → + termo expr'
(29) expr'     → - termo expr'
(30) expr'     → ε
(31) termo     → fator termo'
(32) termo'    → * fator termo'
(33) termo'    → / fator termo'
(34) termo'    → ε
(35) fator     → num_int
(36) fator     → num_real
(37) fator     → id
(38) fator     → ( expr )
(39) fator     → - fator
```

Na forma compacta usada no roteiro:

```
programa  → jornada cmds fimjornada
cmds      → cmd cmds | ε
cmd       → decl | atrib | escrita | cond | laco
decl      → tipo id ;
tipo      → inteiro | real
atrib     → id := expr ;
escrita   → zoltraak arg ;
arg       → texto | expr
cond      → se rel entao cmds senao_opc fimse
senao_opc → senao cmds | ε
laco      → estude rel faca cmds fimestudo
rel       → expr oprel expr
oprel     → < | > | <= | >= | = | <>
expr      → termo expr'
expr'     → + termo expr' | - termo expr' | ε
termo     → fator termo'
termo'    → * fator termo' | / fator termo' | ε
fator     → num_int | num_real | id | ( expr ) | - fator
```

Os não-terminais `expr`, `expr'`, `termo`, `termo'` e `fator` formam a gramática clássica de expressões aritméticas, já sem recursão à esquerda. A única diferença é a alternativa `fator → - fator`, que permite o menos unário (`-a`, `2 - -3`).

## 3. Conjuntos FIRST e FOLLOW

Na tabela, `ε` em FIRST significa que o não-terminal pode derivar a palavra vazia. Para abreviar, o conjunto

> **SEG** = `{ estude, fimestudo, fimjornada, fimse, id, inteiro, real, se, senao, zoltraak }`

é o FOLLOW de todos os não-terminais que representam um comando (`cmd`, `decl`, `atrib`, `escrita`, `cond` e `laco`). Ele é o FIRST de `cmds` (sem `ε`) mais o FOLLOW de `cmds`.

| Não-terminal | FIRST | FOLLOW |
|--------------|-------|--------|
| `programa` | `jornada` | `$` |
| `cmds` | `estude`, `id`, `inteiro`, `real`, `se`, `zoltraak`, `ε` | `fimestudo`, `fimjornada`, `fimse`, `senao` |
| `cmd` | `estude`, `id`, `inteiro`, `real`, `se`, `zoltraak` | SEG |
| `decl` | `inteiro`, `real` | SEG |
| `tipo` | `inteiro`, `real` | `id` |
| `atrib` | `id` | SEG |
| `escrita` | `zoltraak` | SEG |
| `arg` | `(`, `-`, `id`, `num_int`, `num_real`, `texto` | `;` |
| `cond` | `se` | SEG |
| `senao_opc` | `senao`, `ε` | `fimse` |
| `laco` | `estude` | SEG |
| `rel` | `(`, `-`, `id`, `num_int`, `num_real` | `entao`, `faca` |
| `oprel` | `<`, `<=`, `<>`, `=`, `>`, `>=` | `(`, `-`, `id`, `num_int`, `num_real` |
| `expr` | `(`, `-`, `id`, `num_int`, `num_real` | `)`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| `expr'` | `+`, `-`, `ε` | `)`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| `termo` | `(`, `-`, `id`, `num_int`, `num_real` | `)`, `+`, `-`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| `termo'` | `*`, `/`, `ε` | `)`, `+`, `-`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| `fator` | `(`, `-`, `id`, `num_int`, `num_real` | `)`, `*`, `+`, `-`, `/`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |

Como os conjuntos foram obtidos nos casos menos óbvios:

- `FOLLOW(expr)` contém `;` (de `atrib` e `arg`), `)` (de `fator → ( expr )`), os seis operadores relacionais (do primeiro `expr` de `rel`) e `entao` e `faca` (do segundo `expr` de `rel`, pois `rel` é seguido por `entao` ou `faca`).
- `FOLLOW(expr')` = `FOLLOW(expr)`, porque `expr'` aparece só no final de `expr → termo expr'` e de si mesmo.
- `FOLLOW(termo)` = `FIRST(expr') − {ε}` ∪ `FOLLOW(expr)` e, como `expr'` pode ser vazio, entra `+` e `-`. `FOLLOW(termo')` = `FOLLOW(termo)`.
- `FOLLOW(fator)` = `FIRST(termo') − {ε}` ∪ `FOLLOW(termo)`, o que acrescenta `*` e `/`.
- `FOLLOW(cmds)` não tem `$`. Depois dos comandos sempre vem `fimjornada`, `senao`, `fimse` ou `fimestudo`. O arquivo só pode terminar depois do `fimjornada` do programa.

## 4. Tabela de análise LL(1)

Uma tabela com 18 linhas e 31 colunas fica larga demais para o texto, então ela está escrita por produção: cada linha informa em quais terminais (colunas) a produção é colocada na linha do seu não-terminal. As colunas que não aparecem para um não-terminal são células vazias, isto é, erro sintático.

Uma produção `A → α` é colocada na célula `M[A, t]` para todo `t` em FIRST(α). Se `ε` está em FIRST(α), ela também entra em `M[A, t]` para todo `t` em FOLLOW(A).

| Nº | Produção | Escolhida quando o token atual é |
|----|----------|----------------------------------|
| 1 | `programa → jornada cmds fimjornada` | `jornada` |
| 2 | `cmds → cmd cmds` | `estude`, `id`, `inteiro`, `real`, `se`, `zoltraak` |
| 3 | `cmds → ε` | `fimestudo`, `fimjornada`, `fimse`, `senao` |
| 4 | `cmd → decl` | `inteiro`, `real` |
| 5 | `cmd → atrib` | `id` |
| 6 | `cmd → escrita` | `zoltraak` |
| 7 | `cmd → cond` | `se` |
| 8 | `cmd → laco` | `estude` |
| 9 | `decl → tipo id ;` | `inteiro`, `real` |
| 10 | `tipo → inteiro` | `inteiro` |
| 11 | `tipo → real` | `real` |
| 12 | `atrib → id := expr ;` | `id` |
| 13 | `escrita → zoltraak arg ;` | `zoltraak` |
| 14 | `arg → texto` | `texto` |
| 15 | `arg → expr` | `(`, `-`, `id`, `num_int`, `num_real` |
| 16 | `cond → se rel entao cmds senao_opc fimse` | `se` |
| 17 | `senao_opc → senao cmds` | `senao` |
| 18 | `senao_opc → ε` | `fimse` |
| 19 | `laco → estude rel faca cmds fimestudo` | `estude` |
| 20 | `rel → expr oprel expr` | `(`, `-`, `id`, `num_int`, `num_real` |
| 21 | `oprel → <` | `<` |
| 22 | `oprel → >` | `>` |
| 23 | `oprel → <=` | `<=` |
| 24 | `oprel → >=` | `>=` |
| 25 | `oprel → =` | `=` |
| 26 | `oprel → <>` | `<>` |
| 27 | `expr → termo expr'` | `(`, `-`, `id`, `num_int`, `num_real` |
| 28 | `expr' → + termo expr'` | `+` |
| 29 | `expr' → - termo expr'` | `-` |
| 30 | `expr' → ε` | `)`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| 31 | `termo → fator termo'` | `(`, `-`, `id`, `num_int`, `num_real` |
| 32 | `termo' → * fator termo'` | `*` |
| 33 | `termo' → / fator termo'` | `/` |
| 34 | `termo' → ε` | `)`, `+`, `-`, `;`, `<`, `<=`, `<>`, `=`, `>`, `>=`, `entao`, `faca` |
| 35 | `fator → num_int` | `num_int` |
| 36 | `fator → num_real` | `num_real` |
| 37 | `fator → id` | `id` |
| 38 | `fator → ( expr )` | `(` |
| 39 | `fator → - fator` | `-` |

Para cada não-terminal, as linhas da tabela acima que têm o mesmo lado esquerdo cobrem conjuntos de terminais **disjuntos**. É isso que garante que cada célula tem no máximo uma produção.

## 5. Por que a gramática é LL(1)

1. **Sem recursão à esquerda.** As listas e as expressões foram escritas com `cmds → cmd cmds`, `expr'` e `termo'`, que são recursivas à direita. Nenhum não-terminal deriva a si mesmo como primeiro símbolo.
2. **Fatorada.** Nenhum par de alternativas do mesmo não-terminal começa com o mesmo prefixo. As alternativas de `cmd`, por exemplo, começam por tokens diferentes (`inteiro`/`real`, `id`, `zoltraak`, `se`, `estude`).
3. **Alternativas com FIRST disjuntos.** Para cada não-terminal com mais de uma produção, os conjuntos FIRST das alternativas não têm elemento em comum:
   - `cmd`: `{inteiro, real}`, `{id}`, `{zoltraak}`, `{se}`, `{estude}`.
   - `arg`: `{texto}` contra `{(, -, id, num_int, num_real}`.
   - `fator`: `{num_int}`, `{num_real}`, `{id}`, `{(}`, `{-}`.
   - `expr'` e `termo'`: `{+}`, `{-}` e `{*}`, `{/}`.
4. **Produções com `ε` não colidem com as outras.** Quando um não-terminal pode derivar `ε`, o FIRST das outras alternativas não tem elemento em comum com o seu FOLLOW:
   - `cmds`: `FIRST(cmd cmds)` = `{estude, id, inteiro, real, se, zoltraak}`; `FOLLOW(cmds)` = `{fimestudo, fimjornada, fimse, senao}`.
   - `senao_opc`: `FIRST(senao cmds)` = `{senao}`; `FOLLOW(senao_opc)` = `{fimse}`.
   - `expr'`: `{+, -}` contra `FOLLOW(expr')`, que não tem `+` nem `-`.
   - `termo'`: `{*, /}` contra `FOLLOW(termo')`, que não tem `*` nem `/`.
   Em particular, o `senao` opcional não gera o problema do "senão pendente": como `fimse` fecha cada `se`, um `senao` só pode pertencer ao `se` mais interno ainda aberto.
5. **O caso do `-`.** O símbolo `-` aparece em dois lugares, mas não há conflito:
   - Em `fator`, só a produção `fator → - fator` começa com `-`. Ela é escolhida quando o parser *espera um operando*.
   - Em `expr'`, a produção `expr' → - termo expr'` é escolhida quando o parser acabou de ler um operando completo e olha o próximo token.
   - A produção `expr' → ε` só é escolhida com tokens de `FOLLOW(expr')`, e `-` **não** pertence a esse conjunto. Assim, a célula `M[expr', -]` tem apenas a produção 29.
   - Em `2 - -3`, o primeiro `-` é lido por `expr'` (subtração) e o segundo por `fator` (menos unário). A posição decide, sem ambiguidade. O léxico não precisa distinguir os dois: `-` é sempre um único tipo de token.

## 6. Como cada função de `sintatico.c` corresponde à gramática

O analisador é de descida recursiva preditiva: há uma função para cada não-terminal (algumas produções pequenas foram incorporadas à função do não-terminal pai). O token atual (`atual()`) decide qual produção usar e nunca há retrocesso.

| Produção(ões) | Função em `sintatico.c` | Como decide |
|---------------|-------------------------|-------------|
| 1 `programa → jornada cmds fimjornada` | `programa()` | `casar(T_INICIO)`, chama `cmds()`, `casar(T_FIM)` e depois `casar(T_EOF)` (nada pode vir depois do `fimjornada`) |
| 2, 3 `cmds → cmd cmds \| ε` | `cmds()` | Se o token é `fimjornada`, `senao`, `fimse` ou `fimestudo` (FOLLOW), devolve lista vazia (`ε`). Caso contrário, chama `cmd()` e liga o resto da lista em `prox` |
| 4 a 8 `cmd → decl \| atrib \| escrita \| cond \| laco` | `cmd()` | `switch` no token atual: `inteiro`/`real` → `decl()`, `id` → `atrib()`, `zoltraak` → `escrita()`, `se` → `cond()`, `estude` → `laco()`. Qualquer outro token: erro "esperado um comando" |
| 9, 10, 11 `decl → tipo id ;` e `tipo` | `decl()` | O `tipo` é lido dentro de `decl()`: o token `inteiro` ou `real` já foi escolhido por `cmd()`, então só é guardado em `op` e consumido. Depois `casar(T_ID)` e `casar(T_PONTO_VIRGULA)` |
| 12 `atrib → id := expr ;` | `atrib()` | `casar(T_ID)`, `casar(T_ATRIB)`, `expr()`, `casar(T_PONTO_VIRGULA)` |
| 13, 14, 15 `escrita → zoltraak arg ;` e `arg` | `escrita()` | Depois de `zoltraak`, se o token é `texto` usa a produção 14; senão, usa a 15 e chama `expr()`. Fecha com `casar(T_PONTO_VIRGULA)` |
| 16, 17, 18 `cond` e `senao_opc` | `cond()` | `casar(T_SE)`, `rel()`, `casar(T_ENTAO)`, `cmds()`. Se o token é `senao`, usa a produção 17 (consome e chama `cmds()`); senão, usa `ε` (18). Fecha com `casar(T_FIMSE)` |
| 19 `laco → estude rel faca cmds fimestudo` | `laco()` | `casar(T_ENQUANTO)`, `rel()`, `casar(T_FACA)`, `cmds()`, `casar(T_FIMENQUANTO)` |
| 20 a 26 `rel → expr oprel expr` e `oprel` | `rel()` | Chama `expr()`, confere se o token é um dos seis operadores relacionais (`oprel`), consome e chama `expr()` de novo. Se não for, erro "esperado um operador relacional" |
| 27 `expr → termo expr'` | `expr()` | Chama `termo()` e passa o resultado a `expr_linha()` |
| 28, 29, 30 `expr'` | `expr_linha(esq)` | Se o token é `+` ou `-`, lê o operador, chama `termo()` e repete; senão devolve `esq` (`ε`). Recebe o que já foi lido à esquerda, então a árvore fica associativa à esquerda |
| 31 `termo → fator termo'` | `termo()` | Chama `fator()` e passa o resultado a `termo_linha()` |
| 32, 33, 34 `termo'` | `termo_linha(esq)` | Igual a `expr_linha`, com `*` e `/` |
| 35 a 39 `fator` | `fator()` | `switch` no token: `num_int`, `num_real`, `id`, `(` (chama `expr()` e `casar(T_FECHA_PAR)`) ou `-` (cria `N_MENOS_UNARIO` e chama `fator()`). Qualquer outro token: erro "esperado uma expressão" |

Funções de apoio:

| Função | Papel |
|--------|-------|
| `atual()` e `avancar()` | Leem o token atual (lookahead) e avançam um token. O `T_EOF` nunca é ultrapassado |
| `casar(esperado)` | Consome o token se for o esperado; se não for, chama `erro_sintatico` com a descrição do terminal |
| `erro_sintatico(esperado)` | Imprime `Erro sintático na linha N: esperado X, mas foi encontrado 'Y'` (ou `mas o arquivo terminou`) e liga a flag `erro`. Só o primeiro erro é impresso |
| `novo_no`, `copiar_nome` | Criam os nós da árvore (`calloc`) e copiam nomes com limite de tamanho |
| `imprimir_arvore` | Percorre a árvore e imprime um nó por linha, com 2 espaços por nível |

Três pontos em que o código se afasta da tabela de forma intencional:

- **`cmds` e o fim do arquivo.** Pela tabela, `M[cmds, $]` é vazio. No código, `cmds()` também devolve lista vazia quando o token é `T_EOF`. Com isso o erro é reportado por `casar`, na função que esperava um `fimjornada` ou `fimse`, com a mensagem mais útil "esperado 'fimse', mas o arquivo terminou" (teste 11).
- **Parênteses não geram nó.** `fator → ( expr )` devolve a árvore de `expr` sem nó próprio. A precedência já está na forma da árvore.
- **Parada no primeiro erro.** Depois de um erro, a flag `erro` faz todas as funções devolverem `NULL` até `analisar_sintatico`. Não há recuperação de erros.
