# Computabilidade e Complexidade de Algoritmos
Prof. Dr. Leonardo Souto

Projeto Análise e refatoração de algoritmos clássicos

Equipe:
Mateus Martins <br>
Alice Felix <br>
Jessica Viriato <br>
Layssa Evellyn <br>

# Instruções
O desafio. Vocês vão receber o código de um algoritmo clássico da computação, escrito do
jeito mais direto (e mais lento) possível. A missão é analisar esse código com as ferramentas
da disciplina (f(n), O, Ω e Θ), refatorá-lo pelo menos 6 vezes diminuindo a f(n) a cada passo,
provar que cada mudança melhorou de verdade (na conta e na complexidade) e mostrar na
prática, medindo o tempo de execução, que a melhora aparece no computador.

# Algoritmo sorteado: Selection Sort

| entrada de pior caso | tamanhos sugeridos para o experimento | classe da v0 |
| -------------------- | ------------------------------------- | ------------ |
| qualquer vetor (a seleção sempre varre tudo); use aleatório e decrescente | 1.000 a 20.000 | Θ(n²) |

# Convenções e ambiente

**Regras de contagem (as da disciplina).** Atribuição, operação aritmética, comparação, `&&`, incremento e acesso a vetor (`v[i]`) custam 1 cada. O teste do laço roda n + 1 vezes. No `if` conta-se o pior caso: a condição **e** o corpo. Laços triangulares usam 1 + 2 + ... + (n − 1) = n(n − 1)/2. Declaração de parâmetros (`int v[]`, `int n`) não conta, em nenhuma versão.

**Troca.** `aux = v[i]; v[i] = v[menor]; v[menor] = aux;` custa sempre 7 (`aux=` 1 + `v[i]` 1, `v[i]` 1 + `=` 1 + `v[menor]` 1, `v[menor]` 1 + `=` 1).

**Critério de refatoração.** Uma versão só conta se (1) a f(n) do pior caso for menor que a da versão anterior (a tabela de cada versão diz a partir de que n) e (2) a saída for idêntica à da v0 (Etapa 3). Das 6 refatorações, 5 são melhorias do próprio algoritmo (v1, v2, v3, v4 e v6) e 1 é troca de estratégia (v5, seleção dupla, que continua sendo Selection Sort).

**Contador de primitivas.** As versões instrumentadas (`src/contadores.h`) somam as primitivas de cada linha pela mesma regra, com **contagem pessimista**: o corpo do `if` é cobrado em toda volta, como manda a regra do pior caso. Por isso o contador não depende dos dados e deve ser igual à f(n) em qualquer entrada.

**Ambiente do experimento.** Intel Xeon @ 2,10 GHz (máquina virtual com 1 vCPU, 4 GB de RAM), Linux (Ubuntu 24.04), linguagem C, GCC 13.3.0. Todas as versões usam a mesma máquina, as mesmas entradas e as mesmas opções de compilação. Medições principais com `-O2` (mediana de 15 repetições por tamanho, repetições intercaladas entre as versões); comparação extra com `-O0` (mediana de 5 repetições). A máquina é virtual e compartilhada, então alguns pontos isolados têm ruído.

# Etapa 1: análise da versão 0

## Versão 0

  - descrição
  é o código original fornecido<br>

  - código
  ```c
void selecao(int v[], int n) {
  for (int i = 0; i < n; i++) {
      int menor = i;
      for (int j = 0; j < n; j++) {
          if (j > i && v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

- constantes (primitivas)

| primitivas | classif.|
| ---------- | ------- |
| c1 i= | 1  |
| c2 i< | n + 1 |
| c3 i++ | n |
| c4 menor = | n |
| c5 j= | n |
| c6 j< | n² + n |
| c7 j++ | n² |
| c8 j > | n² |
| c9 && | n² |
| c10 v[j] | n² |
| c11 < | n² |
| c12 v[menor] | n²|
| c13 menor= | n² |
| c14 aux= | n |
| c15 v[i] | n |
| c16 v[i] | n |
| c17  = | n |
| c18 v[menor] | n |
| c19 v[menor] | n |
| c20 = | n |

Somando: n² (c6 a c13) = 8n², n (c2 a c6 e c14 a c20) = 12n, constantes (c1 e o "+1" de c2) = 2.

**f(n) = 8n² + 12n + 2** (pior caso, pela regra do `if`).

**Melhor caso.** Num vetor já ordenado o corpo do `if` nunca roda e `v[j] < v[menor]` só é avaliado quando `j > i` (por causa do `&&`): f_melhor(n) = 5,5n² + 10,5n + 2. A f(n) acima é uma cota superior que a v0 não atinge exatamente (para `j ≤ i` o corpo nunca roda), mas ela é a que a regra manda usar. Nos dois casos a classe é a mesma, Θ(n²), então a v0 é **Θ(n²) em todos os casos** (Ω(n²) no melhor, O(n²) no pior).

**Prova de Θ(n²).** Com **c₁ = 8, c₂ = 22 e n₀ = 1** vale c₁·n² ≤ f(n) ≤ c₂·n² para todo n ≥ n₀:
- 8n² ≤ 8n² + 12n + 2, trivial;
- 8n² + 12n + 2 ≤ 22n² equivale a 14n² − 12n − 2 ≥ 0, ou seja, 2(7n + 1)(n − 1) ≥ 0, verdade para n ≥ 1.

(c₁, c₂ e n₀ são constantes: não dependem de n.)

- tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 8 | 22 | 22 |
| 2 | 32 | 58 | 88 |
| 3 | 72 | 110 | 198 |
| 4 | 128 | 178 | 352 |
| 5 | 200 | 262 | 550 |
| 6 | 288 | 362 | 792 |
| 7 | 392 | 478 | 1078 |
| 8 | 512 | 610 | 1408 |

- gráfico das tres curvas

```mermaid
xychart-beta
    title "Gráfico Versão 0"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 1408
    line "c₁·g(n)" [8, 32, 72, 128, 200, 288, 392, 512]
    line "f(n)" [22, 58, 110, 178, 262, 362, 478, 610]
    line "c₂·g(n)" [22, 88, 198, 352, 550, 792, 1078, 1408]
```

# Etapa 2: refatorações (v1 a v6)

As refatorações são cumulativas: cada versão parte da anterior. Para cada uma: o que mudou (antes/depois), por que a saída continua igual, a contagem linha por linha, a nova f(n), a diferença para a versão anterior em n = 1.000 e a classe Θ com c₁, c₂ e n₀. As linhas das tabelas de contagem usam a regra da seção "Convenções".

## Versão 1

  - tipo: melhoria do algoritmo (limite de laço)

  - descrição
  O laço externo roda n vezes, mas na última volta (`i = n - 1`) o trecho que resta tem 1 elemento: o menor dele é ele mesmo e a troca é de `v[n-1]` com `v[n-1]`. Parar em `n - 1` elimina uma volta inteira do laço externo (uma varredura de n elementos e uma troca). O teste do laço passa a gastar 1 primitiva a mais (`n - 1`), mas a volta eliminada custa 8n + 11.<br>

  - o que mudou (antes/depois)

```diff
-  for (int i = 0; i < n; i++) {
+  for (int i = 0; i < n - 1; i++) {
```

  - código:
  ```c
void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
      int menor = i;
      for (int j = 0; j < n; j++) {
          if (j > i && v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

  - por que a saída continua igual
  Na volta `i = n - 1` o menor de `v[n-1..n-1]` é o próprio `v[n-1]`, então a troca não altera o vetor. Cortar essa volta não muda nenhuma posição.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `i = 0` | = | 1 | 1 | 1 |
| `i < n - 1` | −, < | 2 | n | 2n |
| `menor = i` | = | 1 | n − 1 | n − 1 |
| `j = 0` | = | 1 | n − 1 | n − 1 |
| `j < n` | < | 1 | n² − 1 | n² − 1 |
| `if (j > i && v[j] < v[menor])` | j>i, &&, v[j], v[menor], < | 5 | n² − n | 5n² − 5n |
| `menor = j` | = | 1 | n² − n | n² − n |
| `j++` | ++ | 1 | n² − n | n² − n |
| `aux = v[i]` | =, v[i] | 2 | n − 1 | 2n − 2 |
| `v[i] = v[menor]` | v[i], =, v[menor] | 3 | n − 1 | 3n − 3 |
| `v[menor] = aux` | v[menor], = | 2 | n − 1 | 2n − 2 |
| `i++` | ++ | 1 | n − 1 | n − 1 |
| **Soma** | | | | **8n² + 5n − 10** |

  **f(n) = 8n² + 5n − 10**

  - diferença para a versão anterior: f(1.000) passa de 8.012.002 para 8.004.990, ou seja, **7.012 primitivas a menos** (0,1%). Vale f(n) < f_anterior(n) para todo n ≥ 1.

  - classe: **Θ(n²)**. Com **c₁ = 8, c₂ = 9 e n₀ = 2** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: 5n − 10 ≥ 0 para n ≥ 2, então f ≥ 8n²; e n² − 5n + 10 > 0 para todo n (discriminante 25 − 40 < 0), então f ≤ 9n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 8 | 3 | 9 |
| 2 | 32 | 32 | 36 |
| 3 | 72 | 77 | 81 |
| 4 | 128 | 138 | 144 |
| 5 | 200 | 215 | 225 |
| 6 | 288 | 308 | 324 |
| 7 | 392 | 417 | 441 |
| 8 | 512 | 542 | 576 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 1"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 576
    line "c₁·g(n)" [8, 32, 72, 128, 200, 288, 392, 512]
    line "f(n)" [3, 32, 77, 138, 215, 308, 417, 542]
    line "c₂·g(n)" [9, 36, 81, 144, 225, 324, 441, 576]
```

## Versão 2

  - tipo: melhoria do algoritmo (limite de laço)

  - descrição
  No laço interno `j` começa em 0, mas o teste `j > i` descarta todo `j ≤ i`. Começando em `i + 1` essas voltas deixam de existir: o laço interno passa de n voltas por passada para n − 1 − i, e o total passa de n(n − 1) para n(n − 1)/2. É o laço triangular da disciplina. O teste `j > i` ainda está no `if` (a v3 o remove).<br>

  - o que mudou (antes/depois)

```diff
-    for (int j = 0; j < n; j++) {
+    for (int j = i + 1; j < n; j++) {
```

  - código:
  ```c
void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
      int menor = i;
      for (int j = i + 1; j < n; j++) {
          if (j > i && v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

  - por que a saída continua igual
  Para `j ≤ i` o teste `j > i` era sempre falso, então essas voltas nunca atualizavam `menor`. Pular as voltas inúteis mantém as mesmas atualizações de `menor`, na mesma ordem.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `i = 0` | = | 1 | 1 | 1 |
| `i < n - 1` | −, < | 2 | n | 2n |
| `menor = i` | = | 1 | n − 1 | n − 1 |
| `j = i + 1` | +, = | 2 | n − 1 | 2n − 2 |
| `j < n` | < | 1 | (n² + n − 2)/2 | (n² + n − 2)/2 |
| `if (j > i && v[j] < v[menor])` | j>i, &&, v[j], v[menor], < | 5 | (n² − n)/2 | (5n² − 5n)/2 |
| `menor = j` | = | 1 | (n² − n)/2 | (n² − n)/2 |
| `j++` | ++ | 1 | (n² − n)/2 | (n² − n)/2 |
| `aux = v[i]` | =, v[i] | 2 | n − 1 | 2n − 2 |
| `v[i] = v[menor]` | v[i], =, v[menor] | 3 | n − 1 | 3n − 3 |
| `v[menor] = aux` | v[menor], = | 2 | n − 1 | 2n − 2 |
| `i++` | ++ | 1 | n − 1 | n − 1 |
| **Soma** | | | | **4n² + 10n − 11** |

  **f(n) = 4n² + 10n − 11**

  - diferença para a versão anterior: f(1.000) passa de 8.004.990 para 4.009.989, ou seja, **3.995.001 primitivas a menos** (49,9%). Vale f(n) < f_anterior(n) para todo n ≥ 2.

  - classe: **Θ(n²)**. Com **c₁ = 4, c₂ = 7 e n₀ = 2** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: 10n − 11 ≥ 0 para n ≥ 2, então f ≥ 4n²; e 3n² − 10n + 11 > 0 para todo n (discriminante 100 − 132 < 0), então f ≤ 7n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 4 | 3 | 7 |
| 2 | 16 | 25 | 28 |
| 3 | 36 | 55 | 63 |
| 4 | 64 | 93 | 112 |
| 5 | 100 | 139 | 175 |
| 6 | 144 | 193 | 252 |
| 7 | 196 | 255 | 343 |
| 8 | 256 | 325 | 448 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 2"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 448
    line "c₁·g(n)" [4, 16, 36, 64, 100, 144, 196, 256]
    line "f(n)" [3, 25, 55, 93, 139, 193, 255, 325]
    line "c₂·g(n)" [7, 28, 63, 112, 175, 252, 343, 448]
```

## Versão 3

  - tipo: melhoria do algoritmo (teste desnecessário)

  - descrição
  Com `j` começando em `i + 1`, a condição `j > i` é sempre verdadeira. Tirar `j > i &&` economiza 2 primitivas (a comparação e o `&&`) em cada volta do laço interno.<br>

  - o que mudou (antes/depois)

```diff
-      if (j > i && v[j] < v[menor]) {
+      if (v[j] < v[menor]) {
```

  - código:
  ```c
void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
      int menor = i;
      for (int j = i + 1; j < n; j++) {
          if (v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

  - por que a saída continua igual
  Como `j ≥ i + 1`, `j > i` é sempre verdadeiro e `verdadeiro && X` vale `X`. O fluxo do programa não muda.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `i = 0` | = | 1 | 1 | 1 |
| `i < n - 1` | −, < | 2 | n | 2n |
| `menor = i` | = | 1 | n − 1 | n − 1 |
| `j = i + 1` | +, = | 2 | n − 1 | 2n − 2 |
| `j < n` | < | 1 | (n² + n − 2)/2 | (n² + n − 2)/2 |
| `if (v[j] < v[menor])` | v[j], v[menor], < | 3 | (n² − n)/2 | (3n² − 3n)/2 |
| `menor = j` | = | 1 | (n² − n)/2 | (n² − n)/2 |
| `j++` | ++ | 1 | (n² − n)/2 | (n² − n)/2 |
| `aux = v[i]` | =, v[i] | 2 | n − 1 | 2n − 2 |
| `v[i] = v[menor]` | v[i], =, v[menor] | 3 | n − 1 | 3n − 3 |
| `v[menor] = aux` | v[menor], = | 2 | n − 1 | 2n − 2 |
| `i++` | ++ | 1 | n − 1 | n − 1 |
| **Soma** | | | | **3n² + 11n − 11** |

  **f(n) = 3n² + 11n − 11**

  - diferença para a versão anterior: f(1.000) passa de 4.009.989 para 3.010.989, ou seja, **999.000 primitivas a menos** (24,9%). Vale f(n) < f_anterior(n) para todo n ≥ 2.

  - classe: **Θ(n²)**. Com **c₁ = 3, c₂ = 6 e n₀ = 1** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: 11n − 11 ≥ 0 para n ≥ 1, então f ≥ 3n²; e 3n² − 11n + 11 > 0 para todo n (discriminante 121 − 132 < 0), então f ≤ 6n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 3 | 3 | 6 |
| 2 | 12 | 23 | 24 |
| 3 | 27 | 49 | 54 |
| 4 | 48 | 81 | 96 |
| 5 | 75 | 119 | 150 |
| 6 | 108 | 163 | 216 |
| 7 | 147 | 213 | 294 |
| 8 | 192 | 269 | 384 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 3"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 384
    line "c₁·g(n)" [3, 12, 27, 48, 75, 108, 147, 192]
    line "f(n)" [3, 23, 49, 81, 119, 163, 213, 269]
    line "c₂·g(n)" [6, 24, 54, 96, 150, 216, 294, 384]
```

## Versão 4

  - tipo: melhoria do algoritmo (invariante de laço)

  - descrição
  O teste `i < n - 1` recalcula `n - 1` (1 primitiva) a cada um dos n testes, e `n` não muda durante a execução. Calcular `fim = n - 1` uma vez (2 primitivas) antes do laço troca n subtrações por 1. O ganho é pequeno (n − 2 primitivas), mas é real.<br>

  - o que mudou (antes/depois)

```diff
+  int fim = n - 1;
-  for (int i = 0; i < n - 1; i++) {
+  for (int i = 0; i < fim; i++) {
```

  - código:
  ```c
void selecao(int v[], int n) {
  int fim = n - 1;
  for (int i = 0; i < fim; i++) {
      int menor = i;
      for (int j = i + 1; j < n; j++) {
          if (v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

  - por que a saída continua igual
  `n` é parâmetro e não é alterado, então `n - 1` tem o mesmo valor em todos os testes. Guardá-lo em `fim` não muda o fluxo.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `fim = n - 1` | =, − | 2 | 1 | 2 |
| `i = 0` | = | 1 | 1 | 1 |
| `i < fim` | < | 1 | n | n |
| `menor = i` | = | 1 | n − 1 | n − 1 |
| `j = i + 1` | +, = | 2 | n − 1 | 2n − 2 |
| `j < n` | < | 1 | (n² + n − 2)/2 | (n² + n − 2)/2 |
| `if (v[j] < v[menor])` | v[j], v[menor], < | 3 | (n² − n)/2 | (3n² − 3n)/2 |
| `menor = j` | = | 1 | (n² − n)/2 | (n² − n)/2 |
| `j++` | ++ | 1 | (n² − n)/2 | (n² − n)/2 |
| `aux = v[i]` | =, v[i] | 2 | n − 1 | 2n − 2 |
| `v[i] = v[menor]` | v[i], =, v[menor] | 3 | n − 1 | 3n − 3 |
| `v[menor] = aux` | v[menor], = | 2 | n − 1 | 2n − 2 |
| `i++` | ++ | 1 | n − 1 | n − 1 |
| **Soma** | | | | **3n² + 10n − 9** |

  **f(n) = 3n² + 10n − 9**

  - diferença para a versão anterior: f(1.000) passa de 3.010.989 para 3.009.991, ou seja, **998 primitivas a menos** (0,0%). Vale f(n) < f_anterior(n) para todo n ≥ 3.

  - classe: **Θ(n²)**. Com **c₁ = 3, c₂ = 6 e n₀ = 1** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: 10n − 9 ≥ 0 para n ≥ 1, então f ≥ 3n²; e 3n² − 10n + 9 > 0 para todo n (discriminante 100 − 108 < 0), então f ≤ 6n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 3 | 4 | 6 |
| 2 | 12 | 23 | 24 |
| 3 | 27 | 48 | 54 |
| 4 | 48 | 79 | 96 |
| 5 | 75 | 116 | 150 |
| 6 | 108 | 159 | 216 |
| 7 | 147 | 208 | 294 |
| 8 | 192 | 263 | 384 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 4"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 384
    line "c₁·g(n)" [3, 12, 27, 48, 75, 108, 147, 192]
    line "f(n)" [4, 23, 48, 79, 116, 159, 208, 263]
    line "c₂·g(n)" [6, 24, 54, 96, 150, 216, 294, 384]
```

## Versão 5

  - tipo: troca de estratégia (1 de 2 permitidas): seleção dupla

  - descrição
  Em cada passada, em vez de achar só o menor, o laço acha **o menor e o maior** de `v[lo..hi]`, põe o menor em `lo` e o maior em `hi`, e a faixa encolhe dos dois lados (`lo++`, `hi--`). Isso dá ⌊n/2⌋ passadas, cada uma com varredura mais curta (n − 1 − 2k elementos na passada k), em vez de n − 1 passadas. Cada volta do laço interno fica mais cara (o `else if` acrescenta um segundo teste: 9 primitivas em vez de 6 no pior caminho), mas o número de voltas cai de n²/2 para n²/4. Continua sendo Selection Sort: a cada passada seleciona elementos e os troca para a posição final. O pior caminho do `if` / `else if` é "primeiro teste falso, segundo verdadeiro" (3 + 3 + 1 = 7), que acontece quando cada elemento novo é o maior até ali (vetor crescente); a contagem usa esse caminho.<br>

  - o que mudou (antes/depois)

  Antes (v4):
  ```c
void selecao(int v[], int n) {
  int fim = n - 1;
  for (int i = 0; i < fim; i++) {
      int menor = i;
      for (int j = i + 1; j < n; j++) {
          if (v[j] < v[menor]) {
              menor = j;
          }
      }
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
  }
}
  ```

  - código:
  ```c
void selecao(int v[], int n) {
  int lo = 0, hi = n - 1;
  while (lo < hi) {
      int min = lo, max = lo;
      for (int j = lo + 1; j <= hi; j++) {
          if (v[j] < v[min]) {
              min = j;
          } else if (v[j] > v[max]) {
              max = j;
          }
      }
      int aux = v[lo];
      v[lo] = v[min];
      v[min] = aux;
      if (max == lo) {
          max = min;
      }
      aux = v[hi];
      v[hi] = v[max];
      v[max] = aux;
      lo++;
      hi--;
  }
}
  ```

  - por que a saída continua igual
  Invariante: no início de cada passada, `v[0..lo-1]` tem os `lo` menores em ordem, `v[hi+1..n-1]` tem os `lo` maiores em ordem, e `v[lo..hi]` guarda o resto. A passada acha `min` e `max` de `v[lo..hi]` (o `else if` é seguro: se `v[j] < v[min]` então `v[j]` não pode ser maior que `v[max]`, pois `v[max] ≥ v[min]`). Depois da troca `lo ↔ min`, se o maior estava em `lo` ele foi parar na posição `min`, e é isso que `if (max == lo) max = min` corrige antes da troca `hi ↔ max`. Quando `lo ≥ hi` sobra 0 ou 1 elemento, já no lugar. Como são `int`, qualquer ordenação correta dá o mesmo vetor final que a v0.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `lo = 0` | = | 1 | 1 | 1 |
| `hi = n - 1` | =, − | 2 | 1 | 2 |
| `lo < hi` | < | 1 | (n + 2)/2 | (n + 2)/2 |
| `min = lo, max = lo` | =, = | 2 | (n)/2 | n |
| `j = lo + 1` | +, = | 2 | (n)/2 | n |
| `j <= hi` | <= | 1 | (n² + 2n)/4 | (n² + 2n)/4 |
| `if (v[j] < v[min])` | v[j], v[min], < | 3 | (n²)/4 | (3n²)/4 |
| `else if (v[j] > v[max])` | v[j], v[max], > | 3 | (n²)/4 | (3n²)/4 |
| `max = j` | = | 1 | (n²)/4 | (n²)/4 |
| `j++` | ++ | 1 | (n²)/4 | (n²)/4 |
| `aux = v[lo]` | =, v[lo] | 2 | (n)/2 | n |
| `v[lo] = v[min]` | v[lo], =, v[min] | 3 | (n)/2 | (3n)/2 |
| `v[min] = aux` | v[min], = | 2 | (n)/2 | n |
| `if (max == lo) max = min` | ==, = | 2 | (n)/2 | n |
| `aux = v[hi]` | =, v[hi] | 2 | (n)/2 | n |
| `v[hi] = v[max]` | v[hi], =, v[max] | 3 | (n)/2 | (3n)/2 |
| `v[max] = aux` | v[max], = | 2 | (n)/2 | n |
| `lo++; hi--` | ++, -- | 2 | (n)/2 | n |
| **Soma** | | | | **(9n² + 48n + 16)/4** |

(Execuções e totais para n **par**. As três linhas do corpo, `if (v[j] < v[min])`, `else if (v[j] > v[max])` e `max = j`, juntam todas as ocorrências. O caminho "menor atualizado" custa 4 por elemento e fica abaixo do pior caminho de 7.)

  **f(n) = 2,25n² + 12n + 4** para n par; para n ímpar, **f(n) = 2,25n² + 12n − 10,25**

  - diferença para a versão anterior: f(1.000) passa de 3.009.991 para 2.262.004, ou seja, **747.987 primitivas a menos** (24,9%). Vale f(n) < f_anterior(n) para todo n ≥ 5.

  - classe: **Θ(n²)**. Com **c₁ = 2, c₂ = 10 e n₀ = 1** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: para n par, 0,25n² + 12n + 4 > 0 e, para n ímpar, 0,25n² + 12n − 10,25 ≥ 0 (n ≥ 1), então f ≥ 2n²; e 7,75n² − 12n − 4 ≥ 0 para n ≥ 2 (n = 1 conferido na tabela), então f ≤ 10n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 2 | 4 | 10 |
| 2 | 8 | 37 | 40 |
| 3 | 18 | 46 | 90 |
| 4 | 32 | 88 | 160 |
| 5 | 50 | 106 | 250 |
| 6 | 72 | 157 | 360 |
| 7 | 98 | 184 | 490 |
| 8 | 128 | 244 | 640 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 5"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 640
    line "c₁·g(n)" [2, 8, 18, 32, 50, 72, 98, 128]
    line "f(n)" [4, 37, 46, 88, 106, 157, 184, 244]
    line "c₂·g(n)" [10, 40, 90, 160, 250, 360, 490, 640]
```

## Versão 6

  - tipo: melhoria do algoritmo (desenrolar de laço)

  - descrição
  O laço interno da v5 faz, a cada volta, um teste `j <= hi` e um `j++`. Desenrolando, cada volta do `while` processa **dois** elementos (`j` e `j + 1`), então o teste do laço roda uma vez para cada dois elementos. Se a faixa tem um número ímpar de elementos, o `if (j == hi)` trata o que sobra. A economia é 1 primitiva por par de elementos, ou seja, cerca de n²/8 no total.<br>

  - o que mudou (antes/depois)

  Antes (v5), laço interno:
  ```c
for (int j = lo + 1; j <= hi; j++) {
  if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
}
  ```

  Depois (v6), laço interno:
  ```c
int j = lo + 1;
while (j < hi) {                 /* 2 elementos por volta */
  if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
  j++;
  if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
  j++;
}
if (j == hi) {                   /* sobrou 1 elemento */
  if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
}
  ```

  - código:
  ```c
void selecao(int v[], int n) {
  int lo = 0, hi = n - 1;
  while (lo < hi) {
      int min = lo, max = lo;
      int j = lo + 1;
      while (j < hi) {
          if (v[j] < v[min]) {
              min = j;
          } else if (v[j] > v[max]) {
              max = j;
          }
          j++;
          if (v[j] < v[min]) {
              min = j;
          } else if (v[j] > v[max]) {
              max = j;
          }
          j++;
      }
      if (j == hi) {
          if (v[j] < v[min]) {
              min = j;
          } else if (v[j] > v[max]) {
              max = j;
          }
      }
      int aux = v[lo];
      v[lo] = v[min];
      v[min] = aux;
      if (max == lo) {
          max = min;
      }
      aux = v[hi];
      v[hi] = v[max];
      v[max] = aux;
      lo++;
      hi--;
  }
}
  ```

  - por que a saída continua igual
  Os elementos continuam sendo examinados um a um, na mesma ordem (`j`, `j+1`, `j+2`, ...), com os mesmos testes e as mesmas atualizações de `min` e `max`. O laço `while (j < hi)` só entra quando existem `j` e `j + 1` dentro da faixa; ao sair, `j == hi` (sobrou um) ou `j == hi + 1` (não sobrou nenhum), e o `if (j == hi)` cobre o primeiro caso.<br>

  - constantes

| Linha | Primitivas | Custo | Execuções | Total |
| :--- | :--- | :---: | :--- | :--- |
| `lo = 0` | = | 1 | 1 | 1 |
| `hi = n - 1` | =, − | 2 | 1 | 2 |
| `lo < hi` | < | 1 | (n + 2)/2 | (n + 2)/2 |
| `min = lo, max = lo` | =, = | 2 | (n)/2 | n |
| `j = lo + 1` | +, = | 2 | (n)/2 | n |
| `j < hi` | < | 1 | (n² + 2n)/8 | (n² + 2n)/8 |
| `if (v[j] < v[min])` | v[j], v[min], < | 3 | (n²)/4 | (3n²)/4 |
| `else if (v[j] > v[max])` | v[j], v[max], > | 3 | (n²)/4 | (3n²)/4 |
| `max = j` | = | 1 | (n²)/4 | (n²)/4 |
| `j++` | ++ | 1 | (n² − 2n)/4 | (n² − 2n)/4 |
| `if (j == hi)` | == | 1 | (n)/2 | (n)/2 |
| `aux = v[lo]` | =, v[lo] | 2 | (n)/2 | n |
| `v[lo] = v[min]` | v[lo], =, v[min] | 3 | (n)/2 | (3n)/2 |
| `v[min] = aux` | v[min], = | 2 | (n)/2 | n |
| `if (max == lo) max = min` | ==, = | 2 | (n)/2 | n |
| `aux = v[hi]` | =, v[hi] | 2 | (n)/2 | n |
| `v[hi] = v[max]` | v[hi], =, v[max] | 3 | (n)/2 | (3n)/2 |
| `v[max] = aux` | v[max], = | 2 | (n)/2 | n |
| `lo++; hi--` | ++, -- | 2 | (n)/2 | n |
| **Soma** | | | | **(17n² + 94n + 32)/8** |

(Execuções e totais para n **par**. As três linhas do corpo, `if (v[j] < v[min])`, `else if (v[j] > v[max])` e `max = j`, juntam todas as ocorrências (as duas dentro do `while` e a do `if (j == hi)`). O caminho "menor atualizado" custa 4 por elemento e fica abaixo do pior caminho de 7.)

  **f(n) = 2,125n² + 11,75n + 4** para n par; para n ímpar, **f(n) = 2,125n² + 12,5n − 10,625**

  - diferença para a versão anterior: f(1.000) passa de 2.262.004 para 2.136.754, ou seja, **125.250 primitivas a menos** (5,5%). Vale f(n) < f_anterior(n) para todo n ≥ 4.

  - classe: **Θ(n²)**. Com **c₁ = 2, c₂ = 9 e n₀ = 1** vale c₁·n² ≤ f(n) ≤ c₂·n² para n ≥ n₀: para n par, 0,125n² + 11,75n + 4 > 0 e, para n ímpar, 0,125n² + 12,5n − 10,625 ≥ 0 (n ≥ 1), então f ≥ 2n²; e 6,875n² − 11,75n − 4 ≥ 0 para n ≥ 2 (n = 1 conferido na tabela), então f ≤ 9n².

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 2 | 4 | 9 |
| 2 | 8 | 36 | 36 |
| 3 | 18 | 46 | 81 |
| 4 | 32 | 85 | 144 |
| 5 | 50 | 105 | 225 |
| 6 | 72 | 151 | 324 |
| 7 | 98 | 181 | 441 |
| 8 | 128 | 234 | 576 |

  - gráfico

```mermaid
xychart-beta
    title "Gráfico Versão 6"
    x-axis [1,2,3,4,5,6,7,8]
    y-axis "resultados" 0 --> 576
    line "c₁·g(n)" [2, 8, 18, 32, 50, 72, 98, 128]
    line "f(n)" [4, 36, 46, 85, 105, 151, 181, 234]
    line "c₂·g(n)" [9, 36, 81, 144, 225, 324, 441, 576]
```

## Tabela de evolução

| versão | o que mudou | f(n) | classe Θ | f(1.000) | a menos que a anterior |
| :---: | :--- | :--- | :---: | ---: | ---: |
| v0 | código original | 8n² + 12n + 2 | Θ(n²) | 8.012.002 | - |
| v1 | laço externo para em `n - 1` | 8n² + 5n − 10 | Θ(n²) | 8.004.990 | 7.012 |
| v2 | laço interno começa em `i + 1` | 4n² + 10n − 11 | Θ(n²) | 4.009.989 | 3.995.001 |
| v3 | remove o teste `j > i &&` | 3n² + 11n − 11 | Θ(n²) | 3.010.989 | 999.000 |
| v4 | tira `n - 1` do teste do laço (`fim`) | 3n² + 10n − 9 | Θ(n²) | 3.009.991 | 998 |
| v5 | seleção dupla: menor e maior na mesma passada | 2,25n² + 12n + 4 (n par) | Θ(n²) | 2.262.004 | 747.987 |
| v6 | laço interno desenrolado (2 por volta) | 2,125n² + 11,75n + 4 (n par) | Θ(n²) | 2.136.754 | 125.250 |

Total teórico: f(1.000) cai de 8.012.002 (v0) para 2.136.754 (v6), o que dá **3,7 vezes** menos primitivas. A classe nunca mudou (todas são Θ(n²)): as 6 refatorações mexem só na constante do termo dominante, que vai de 8 para 2,125.

## Tentativas descartadas (e por quê)

Estas ideias parecem melhorias, mas **não diminuem a f(n) do pior caso** pela regra de contagem, então não contam como refatoração (valem como observação). Todas partem da v3.

| ideia | f(n) | f(1.000) | contra a v3 (3.010.989) | motivo |
| :--- | :--- | ---: | ---: | :--- |
| `if (menor != i)` antes da troca | 3n² + 12n − 12 | 3.011.988 | +999 | no pior caso o teste é cobrado e a troca também; só soma 1 por passada |
| guardar `valorMenor = v[menor]` e comparar com ele | 3,5n² + 12,5n − 13 | 3.512.487 | +501.498 | a comparação fica 1 primitiva mais barata (sem `v[menor]`), mas o corpo do `if` passa de 1 para 3 (`valorMenor = v[j]`): +1 por volta do laço interno, e +2 por passada para inicializar `valorMenor` |
| guardar `atual = v[j]` e `valorMenor` | mesma conta da anterior | | | guardar `v[j]` em `atual` gasta 1 atribuição para economizar 1 leitura |

Essas ideias podem ajudar na prática em vetores aleatórios (o corpo do `if` roda poucas vezes), mas a f(n) do pior caso, que é a que a disciplina compara, sobe.

# Etapa 3: testes de correção

O programa `src/teste.c` compara cada versão (v1 a v6) com a v0 e também confere se o resultado está ordenado.

- **2.000 vetores aleatórios** (tamanho de 1 a 80, valores entre −50 e 50, com muitos repetidos e negativos) e **20 vetores maiores** (500 a 999 elementos);
- **casos de borda**: vetor vazio, 1 elemento, 2 elementos (ordenado e invertido), todos iguais, já ordenado, ordem inversa, negativos, `INT_MIN`/`INT_MAX` misturados e repetidos.

Resultado da execução:

```
Casos de borda: 60 comparações | aleatórios: 2000 vetores (+20 grandes) x 6 versões
Total de comparações com a v0: 12180 | falhas: 0
RESULTADO: TODAS AS VERSÕES EQUIVALENTES À V0
```

# Etapa 4: experimento

Entradas: **aleatória**, **decrescente** (os dois tipos pedidos) e **crescente**, que é o pior caso da seleção dupla (v5 e v6). Tamanhos: 1.000, 2.000, 4.000, 6.000, 8.000, 10.000, 15.000 e 20.000 (8 tamanhos). Só o algoritmo entra no cronômetro; a entrada é gerada fora e **copiada antes de cada repetição**. O resultado é usado (soma de controle impressa no fim) para o compilador não apagar o cálculo.

## Contador de primitivas

O contador (`src/contadores.h`) bate com a f(n) em todas as versões e tamanhos:

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 | = f(n)? |
|---|---|---|---|---|---|---|---|---|
| 1.000 | 8.012.002 | 8.004.990 | 4.009.989 | 3.010.989 | 3.009.991 | 2.262.004 | 2.136.754 | sim |
| 2.000 | 32.024.002 | 32.009.990 | 16.019.989 | 12.021.989 | 12.019.991 | 9.024.004 | 8.523.504 | sim |
| 4.000 | 128.048.002 | 128.019.990 | 64.039.989 | 48.043.989 | 48.039.991 | 36.048.004 | 34.047.004 | sim |
| 6.000 | 288.072.002 | 288.029.990 | 144.059.989 | 108.065.989 | 108.059.991 | 81.072.004 | 76.570.504 | sim |
| 8.000 | 512.096.002 | 512.039.990 | 256.079.989 | 192.087.989 | 192.079.991 | 144.096.004 | 136.094.004 | sim |
| 10.000 | 800.120.002 | 800.049.990 | 400.099.989 | 300.109.989 | 300.099.991 | 225.120.004 | 212.617.504 | sim |
| 15.000 | 1.800.180.002 | 1.800.074.990 | 900.149.989 | 675.164.989 | 675.149.991 | 506.430.004 | 478.301.254 | sim |
| 20.000 | 3.200.240.002 | 3.200.099.990 | 1.600.199.989 | 1.200.219.989 | 1.200.199.991 | 900.240.004 | 850.235.004 | sim |

## Tempo de execução (ms, mediana, `-O2`)

### Entrada aleatória

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0.50 | 0.50 | 0.30 | 0.26 | 0.26 | 0.60 | 0.20 |
| 2.000 | 1.85 | 1.84 | 1.07 | 0.95 | 0.95 | 2.38 | 0.69 |
| 4.000 | 7.07 | 6.63 | 4.38 | 3.37 | 3.43 | 8.90 | 2.36 |
| 6.000 | 15.93 | 15.77 | 8.96 | 7.95 | 7.95 | 21.74 | 5.64 |
| 8.000 | 29.05 | 28.20 | 16.07 | 14.08 | 14.14 | 39.99 | 10.08 |
| 10.000 | 45.64 | 43.97 | 24.59 | 21.62 | 21.91 | 62.18 | 15.24 |
| 15.000 | 104.62 | 96.50 | 53.74 | 46.95 | 47.13 | 134.87 | 33.64 |
| 20.000 | 180.28 | 173.14 | 96.85 | 85.81 | 89.47 | 252.17 | 61.75 |

```mermaid
xychart-beta
    title "Tempo x n, entrada aleatoria, -O2"
    x-axis [1000,2000,4000,6000,8000,10000,15000,20000]
    y-axis "tempo (ms)" 0 --> 260
    line "v0" [0.50, 1.85, 7.07, 15.93, 29.05, 45.64, 104.62, 180.28]
    line "v1" [0.50, 1.84, 6.63, 15.77, 28.20, 43.97, 96.50, 173.14]
    line "v2" [0.30, 1.07, 4.38, 8.96, 16.07, 24.59, 53.74, 96.85]
    line "v3" [0.26, 0.95, 3.37, 7.95, 14.08, 21.62, 46.95, 85.81]
    line "v4" [0.26, 0.95, 3.43, 7.95, 14.14, 21.91, 47.13, 89.47]
    line "v5" [0.60, 2.38, 8.90, 21.74, 39.99, 62.18, 134.87, 252.17]
    line "v6" [0.20, 0.69, 2.36, 5.64, 10.08, 15.24, 33.64, 61.75]
```

<details>
<summary>Entrada decrescente</summary>

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0.49 | 0.49 | 0.28 | 0.22 | 0.22 | 0.13 | 0.09 |
| 2.000 | 1.89 | 1.91 | 1.09 | 0.87 | 0.87 | 0.54 | 0.38 |
| 4.000 | 8.74 | 12.85 | 7.11 | 6.55 | 6.37 | 3.96 | 2.44 |
| 6.000 | 25.91 | 25.08 | 15.59 | 11.79 | 12.30 | 7.29 | 5.24 |
| 8.000 | 29.91 | 29.72 | 16.95 | 13.46 | 13.40 | 8.36 | 5.87 |
| 10.000 | 46.66 | 45.89 | 30.16 | 22.88 | 21.37 | 13.11 | 9.32 |
| 15.000 | 108.17 | 109.10 | 58.96 | 48.02 | 47.35 | 30.72 | 21.87 |
| 20.000 | 185.42 | 210.15 | 108.57 | 85.77 | 84.08 | 52.16 | 36.21 |

```mermaid
xychart-beta
    title "Tempo x n, entrada decrescente, -O2"
    x-axis [1000,2000,4000,6000,8000,10000,15000,20000]
    y-axis "tempo (ms)" 0 --> 220
    line "v0" [0.49, 1.89, 8.74, 25.91, 29.91, 46.66, 108.17, 185.42]
    line "v1" [0.49, 1.91, 12.85, 25.08, 29.72, 45.89, 109.10, 210.15]
    line "v2" [0.28, 1.09, 7.11, 15.59, 16.95, 30.16, 58.96, 108.57]
    line "v3" [0.22, 0.87, 6.55, 11.79, 13.46, 22.88, 48.02, 85.77]
    line "v4" [0.22, 0.87, 6.37, 12.30, 13.40, 21.37, 47.35, 84.08]
    line "v5" [0.13, 0.54, 3.96, 7.29, 8.36, 13.11, 30.72, 52.16]
    line "v6" [0.09, 0.38, 2.44, 5.24, 5.87, 9.32, 21.87, 36.21]
```

</details>

<details>
<summary>Entrada crescente (pior caso da seleção dupla)</summary>

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0.46 | 0.46 | 0.24 | 0.21 | 0.21 | 0.60 | 0.17 |
| 2.000 | 1.82 | 1.75 | 0.96 | 0.85 | 0.85 | 2.43 | 0.67 |
| 4.000 | 7.19 | 6.93 | 3.81 | 3.37 | 3.36 | 9.86 | 2.67 |
| 6.000 | 16.62 | 15.39 | 8.48 | 7.52 | 7.61 | 22.35 | 6.09 |
| 8.000 | 28.56 | 27.19 | 15.03 | 13.29 | 13.27 | 38.51 | 10.34 |
| 10.000 | 44.70 | 42.67 | 23.54 | 20.91 | 20.89 | 62.00 | 16.86 |
| 15.000 | 104.60 | 99.46 | 58.19 | 64.67 | 66.22 | 149.41 | 40.77 |
| 20.000 | 195.04 | 181.38 | 97.84 | 85.87 | 84.69 | 249.38 | 87.12 |

```mermaid
xychart-beta
    title "Tempo x n, entrada crescente, -O2"
    x-axis [1000,2000,4000,6000,8000,10000,15000,20000]
    y-axis "tempo (ms)" 0 --> 250
    line "v0" [0.46, 1.82, 7.19, 16.62, 28.56, 44.70, 104.60, 195.04]
    line "v1" [0.46, 1.75, 6.93, 15.39, 27.19, 42.67, 99.46, 181.38]
    line "v2" [0.24, 0.96, 3.81, 8.48, 15.03, 23.54, 58.19, 97.84]
    line "v3" [0.21, 0.85, 3.37, 7.52, 13.29, 20.91, 64.67, 85.87]
    line "v4" [0.21, 0.85, 3.36, 7.61, 13.27, 20.89, 66.22, 84.69]
    line "v5" [0.60, 2.43, 9.86, 22.35, 38.51, 62.00, 149.41, 249.38]
    line "v6" [0.17, 0.67, 2.67, 6.09, 10.34, 16.86, 40.77, 87.12]
```

</details>

## Tempo ÷ f(n) (picossegundos por primitiva, `-O2`, entrada aleatória)

Se a análise estiver certa, a razão fica parada quando n cresce:

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 62 | 63 | 74 | 87 | 87 | 265 | 91 |
| 2.000 | 58 | 57 | 67 | 79 | 79 | 264 | 81 |
| 4.000 | 55 | 52 | 68 | 70 | 71 | 247 | 69 |
| 6.000 | 55 | 55 | 62 | 74 | 74 | 268 | 74 |
| 8.000 | 57 | 55 | 63 | 73 | 74 | 278 | 74 |
| 10.000 | 57 | 55 | 61 | 72 | 73 | 276 | 72 |
| 15.000 | 58 | 54 | 60 | 70 | 70 | 266 | 70 |
| 20.000 | 56 | 54 | 61 | 71 | 75 | 280 | 73 |

```mermaid
xychart-beta
    title "Tempo / f(n) x n, aleatoria, -O2"
    x-axis [1000,2000,4000,6000,8000,10000,15000,20000]
    y-axis "ps por primitiva" 0 --> 300
    line "v0" [62.3, 57.8, 55.2, 55.3, 56.7, 57.0, 58.1, 56.3]
    line "v1" [62.9, 57.4, 51.8, 54.7, 55.1, 55.0, 53.6, 54.1]
    line "v2" [74.1, 66.8, 68.4, 62.2, 62.8, 61.5, 59.7, 60.5]
    line "v3" [87.5, 78.8, 70.2, 73.5, 73.3, 72.0, 69.5, 71.5]
    line "v4" [86.7, 79.2, 71.4, 73.6, 73.6, 73.0, 69.8, 74.5]
    line "v5" [264.9, 264.1, 246.9, 268.2, 277.5, 276.2, 266.3, 280.1]
    line "v6" [91.5, 80.7, 69.3, 73.7, 74.1, 71.7, 70.3, 72.6]
```

Em cada versão a razão varia pouco entre 2.000 e 20.000 (por exemplo, v0 fica entre 55 e 58 ps), e o tempo em n = 20.000 é cerca de 4 vezes o tempo em n = 10.000 (de 3,9 a 4,1 vezes, conforme a versão). Isso confirma o crescimento quadrático previsto pela análise. As razões **diferem entre versões** (a v5 gasta cerca de 280 ps por primitiva e a v0, 56 ps): a f(n) trata todas as primitivas como iguais, e no computador não são.

## Ganho total (`-O2`)

Quantas vezes cada versão é mais rápida que a v0 em n = 20.000 (o maior n que todas rodam):

| entrada | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| aleatorio | 1.00x | 1.04x | 1.86x | 2.10x | 2.01x | 0.71x | 2.92x |
| decrescente | 1.00x | 0.88x | 1.71x | 2.16x | 2.21x | 3.55x | 5.12x |
| crescente | 1.00x | 1.08x | 1.99x | 2.27x | 2.30x | 0.78x | 2.24x |

A v6 é **2,9x** mais rápida que a v0 na entrada aleatória, **5,1x** na decrescente e **2,2x** na crescente (v0: 180,3 ms; v6: 61,8 ms, 36,2 ms e 87,1 ms).

## Comparação sem otimização (`-O0`)

<details>
<summary>Tempos em ms, entrada aleatória (-O0)</summary>

| n | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| 1.000 | 0.97 | 0.92 | 0.62 | 0.56 | 0.59 | 0.48 | 0.41 |
| 2.000 | 3.64 | 3.50 | 2.52 | 2.23 | 2.29 | 1.87 | 1.72 |
| 4.000 | 13.97 | 13.86 | 9.70 | 8.42 | 8.55 | 7.21 | 6.20 |
| 6.000 | 32.10 | 31.16 | 21.80 | 18.68 | 19.79 | 16.47 | 13.91 |
| 8.000 | 52.34 | 53.46 | 37.74 | 32.56 | 33.41 | 28.82 | 24.45 |
| 10.000 | 86.01 | 84.94 | 58.77 | 51.36 | 51.96 | 45.08 | 37.96 |
| 15.000 | 192.47 | 199.88 | 132.19 | 115.88 | 117.85 | 101.94 | 85.64 |
| 20.000 | 339.28 | 340.05 | 281.28 | 212.30 | 206.63 | 188.41 | 152.95 |

</details>

Ganho sobre a v0 em n = 20.000 com `-O0`:

| entrada | v0 | v1 | v2 | v3 | v4 | v5 | v6 |
|---|---|---|---|---|---|---|---|
| aleatorio | 1.00x | 1.00x | 1.21x | 1.60x | 1.64x | 1.80x | 2.22x |
| decrescente | 1.00x | 0.89x | 1.26x | 1.64x | 1.68x | 3.31x | 3.57x |
| crescente | 1.00x | 0.92x | 1.41x | 1.40x | 1.57x | 1.63x | 2.04x |

# Etapa 5: conclusão

**Qual refatoração rendeu mais.** Na conta, a **v2** (laço interno começando em `i + 1`): corta a f(1.000) de 8.004.990 para 4.009.989, quase pela metade (−49,9%), porque o termo dominante passa de 8n² para 4n². Na medição ela também é a maior queda isolada entre as versões simples: com `-O2` e entrada aleatória, de 173,1 ms (v1) para 96,8 ms (v2) em n = 20.000 (−44,1%). A v3 e a v5 também cortam cerca de um quarto da f(n) cada uma. As demais (v1, v4) mexem em termos de ordem n e valem muito menos: v1 tira 7n + 12 primitivas de 8 milhões e v4 tira n − 2.

**Alguma mudou a classe?** Nenhuma. Todas as versões são Θ(n²): o Selection Sort continua comparando todos os pares restantes. As refatorações só reduziram a constante do termo dominante (8 → 4 → 3 → 2,25 → 2,125). Como o enunciado pede para o Selection Sort continuar sendo Selection Sort, era esperado.

**Onde teoria e medição discordaram.**
- **v1 e v4 (ganho teórico mínimo).** A v1 reduz a f(n) em 0,0875% e a v4 em 0,0331%, menos que o ruído da máquina. Nas medições elas aparecem entre 0,9 e 1,1 vezes a v0 (v1) e entre 2,0 e 2,3 vezes (v4), conforme a entrada: não dá para distinguir ganho de ruído.
- **v5 (seleção dupla).** A teoria diz que a v5 faz 24,9% menos primitivas que a v4. Com `-O2` ela ficou **mais lenta** que a v0 em vetor aleatório (252,2 ms contra 180,3 ms em n = 20.000) e em vetor crescente (249,4 ms contra 195,0 ms); só ganhou na decrescente (52,2 ms, contra 84,1 ms da v4). Com `-O0` a v5 volta a ser mais rápida que a v4, como a teoria prevê, mas com ganho bem menor que o previsto (aleatório: 188,4 ms na v5 contra 206,6 ms na v4). A conta de primitivas supõe que cada primitiva custa o mesmo, e com `-O2` o compilador deixou o laço simples da v3/v4 muito barato (a razão é de cerca de 73 ps por primitiva), enquanto o laço da v5, com dois testes dependentes de `min` e `max`, ficou perto de 270 ps por primitiva. Não investigamos a causa a fundo (seria preciso olhar o assembly e contadores de hardware); as hipóteses mais prováveis são a dependência entre cada leitura de `v[min]`/`v[max]` e a atualização do índice na volta anterior, e desvios que o processador erra.
- **v6 (desenrolar).** A teoria prevê só cerca de 5% de ganho sobre a v5 (a f(1.000) cai de 2.262.004 para 2.136.754). Na prática a v6 é 4,1 vezes mais rápida que a v5 com `-O2` (aleatório: 252,2 ms contra 61,8 ms). Um ganho tão maior que o previsto indica que o desenrolar mudou o código gerado pelo compilador, não apenas o número de testes de laço; isso a f(n) não captura.
- **Efeito do compilador.** Com `-O2` a v0 já é rápida: a razão de 57 ps por primitiva é bem menor que um ciclo de 2,1 GHz (cerca de 476 ps), então o compilador eliminou boa parte do trabalho que a f(n) conta (por exemplo, mantendo valores em registradores). Com `-O0` a razão da v0 sobe para cerca de 106 ps. O ganho total da v0 para a v6 em vetor aleatório é de 2,9x com `-O2` e 2,2x com `-O0`, contra 3,7x previstos pela conta.
- **Cache.** Nos tamanhos testados o vetor tem no máximo 80 KB (20.000 ints) e não vimos mudança de comportamento com n (a razão tempo ÷ f(n) é estável), então não houve efeito de cache visível. Tamanhos bem maiores não foram testados.

**Ganho total.** Teoria: 3,7x menos primitivas (v0 para v6, n = 1.000). Medição com `-O2` em n = 20.000: 2,9x (aleatório), 5,1x (decrescente) e 2,2x (crescente); com `-O0`: 2,2x (aleatório), 3,6x (decrescente) e 2,0x (crescente). O ganho prático depende do tipo de entrada, e é o maior na entrada decrescente.

**Limitações.** Máquina virtual compartilhada (1 vCPU): há ruído em pontos isolados (por exemplo, a coluna de 4.000 e a de 15.000 elementos em algumas entradas). Usamos mediana de 15 repetições (5 no `-O0`) com as repetições intercaladas entre as versões. Os números devem ser medidos de novo na máquina de apresentação.

# Como reproduzir

Os códigos estão na pasta `src/`:

| arquivo | conteúdo |
| :--- | :--- |
| `versoes.h` | as 7 versões (v0 a v6) |
| `contadores.h` | as 7 versões instrumentadas com o contador de primitivas |
| `teste.c` | teste de equivalência (cada versão contra a v0) |
| `experimento.c` | medição de tempo e contador |

```bash
cd src
gcc -O2 -o teste teste.c && ./teste                          # Etapa 3
gcc -O2 -DREPS=15 -o experimento experimento.c               # Etapa 4 (padrão: REPS=5)
./experimento contar > contadores.csv                        # contador x f(n)
./experimento tempo  > tempos_O2.csv                         # tempos em ns (mediana)
gcc -O0 -o experimento_O0 experimento.c && ./experimento_O0 tempo > tempos_O0.csv
```

