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
prática, medindo o tempo de execução, que a melhora aparece no computador

# Algorítimo sorteado: Selection Sort

| entrada de pior caso | tamanhos sugeridos para o experimento | classe da v0 |
| -------------------- | ------------------------------------- | ------------ |
| qualquer vetor (a seleção sempre varre tudo); use aleatório e decrescente | 1.000 a 20.000 | Θ(n²) |


# Versão 0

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

f(n) = 8n² + 12n + 2

c1 = 8n²
c2 = 12n

- tabela

| n  | c₁·g(n)|   f(n)  |c₂·g(n)|
| -- | ------ | ------- | ----  |
| 1  | 8      | 22      | 22    |
| 2  | 32     | 58      | 88    |
| 3  | 72     | 110     | 198   |
| 4  | 128    | 178     | 352   |
| 5  | 200    | 262     | 550   |
| 6  | 288    | 362     | 792   |
| 7  | 392    | 478     | 1078  |
| 8  | 512    | 610     | 1408  |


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

  - Algoritmo (Fibonacci): a análise é a recorrência T(n), calculada na tabela, como na última aula
  ```c
  int fibonacci(int n) {
    if (n <= 1)           // c1
        return n;         // c2
    return fibonacci(n - 1) + fibonacci(n - 2);  // c3 + c4
  } 
  ```
  T(n)=T(n−1)+T(n−2)+c<br>

  com condições de base:<br>
  T(0)=T(1)=1<br>
  T(0)=T(1)=1<br>

  A solução dessa recorrência é exponencial:<br>
  T(n)=Θ(φn),φ=1+52≈1,618<br>
  T(n)=Θ(φn),φ=21+5<br>
  ​​≈1,618<br>

  De forma mais precisa:<br>
  T(n)=2⋅Fn+1−1<br>
  T(n)=2⋅Fn+1​−1<br>


  Tempo de execução: 0.000006 segundos
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000 

 
# Versão 1
  - descrição
  podemos melhorar o primeiro for substituindo i < n por i < n - 1 . Isso reduz uma iteração do primeiro laço e evita verificações desnecessárias.<br>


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
  - constantes

| Código | Instrução/Expressão | Frequência |
| :--- | :--- | :--- |
| c1 | v[] | 1 |
| c2 | int n | 1 |
| c3 | = 0 | 1 |
| c4 | < n | n + 1 |
| c5 | - 1 | n |
| c6 | i++ | n |
| c7 | = i | n |
| c8 | = 0 | n |
| c9 | < n | n² + n |
| c10 | j++ | n² |
| c11 | > | n² |
| c12 | && | n² |
| c13 | v[j] | n² |
| c14 | < v[menor] | n² |
| c15 | = j | n² |
| c16 | = v[j] | n |
| c17 | v[j] | n |
| c18 | = v[menor] | n |
| c19 | v[menor] | n |
| c20 | = aux | n |

f(n) = 7n + 11n + 4.

  - tabela

| n  | c₁·g(n) = 7n²|   f(n) = 7n² +11n + 4  |c₂·g(n) = 22n²|
| -- | ------ | ------- | ----  |
| 1  | 7      | 22      | 22    |
| 2  | 28     | 54      | 88    |
| 3  | 63     | 100     | 198   |
| 4  | 112    | 160     | 352   |
| 5  | 175    | 234     | 550   |
| 6  | 252    | 322     | 792   |
| 7  | 343    | 424     | 1078  |
| 8  | 448    | 540     | 1408  |

  - gráfico
  
  O termo dominante é 7n , então f(n) cresce como n . Para n ≥ 12, vale f(n) ≤ 8n , logo f(n) = O(n ).

  ```mermaid
  xychart-beta
      title "Gráfico Versão 1"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1408
      line "c₁·g(n)" [7,28,63,112,175,252,343,448]
      line "f(n)" [22,54,100,160,234,322,424,540]
      line "c₂·g(n)" [22, 88, 198, 352, 550, 792, 1078, 1408]
  ```


  - algorítimo recursivo

  ideia: achar o menor elemento de v[i..n-1], trocá-lo com v[i] e chamar a função para o restante do vetor (i + 1).<br>

  ```c
  int indiceMenor(int v[], int i, int n) {
  int menor = i;
  for (int j = i + 1; j < n; j++)
  if (v[j] < v[menor])
  menor = j;
  return menor;
  }
  void selecaoRec(int v[], int i, int n) {
  if (i >= n - 1) // caso base
  return;
  int menor = indiceMenor(v, i, n);
  int aux = v[i];
  v[i] = v[menor];
  v[menor] = aux;
  selecaoRec(v, i + 1, n); // chamada recursiva
  }
  // uso: selecaoRec(v, 0, n);
  ```
  T(n,0)=(n−1)+(n−2)+(n−3)+⋯+1+O(1)<br>

  T(n)=∑k=1n−1k=(n−1)⋅n2=n2−n2T(n)=∑k=1n−1​k=2(n−1)⋅n​=2n2−n​<br>
  
  Resultado<br>

  T(n)=n2−n2T(n)=2n2−n​<br>

  T(n)=Θ(n2)T(n)=Θ(n2)<br>

  Tempo de execução: 0.000005 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>
  
# Versão 2

  - descrição
  podemos melhorar o segundo for substituindo j = 0 por int j = i + 1. Pois o código estava percorrendo posições que não precisa verificar.<br>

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
  - constantes 

  | Código | Trecho de Código | Frequência |
| :--- | :--- | :--- |
| c1 | `v[]` | 1 |
| c2 | `int n` | 1 |
| c3 | `= 0` | 1 |
| c4 | `< n` | n + 1 |
| c5 | `- 1` | n |
| c6 | `i++` | n |
| c7 | `= i` | n |
| c8 | `j =` | n |
| c9 | `+ 1` | n |
| c10 | `< n` | n² + n |
| c11 | `j++` | n² |
| c12 | `>` | n² |
| c13 | `&&` | n² |
| c14 | `v[j]` | n² |
| c15 | `< v[menor]` | n² |
| c16 | `= j` | n² |
| c17 | `= v[i]` | n |
| c18 | `v[i]` | n |
| c19 | `= v[menor]` | n |
| c20 | `v[menor]` | n |
| c21 | `= aux` | n |

Somando tudo: f(n) = 7n2 + 12n + 4.<br>

  - tabela

| n  | c₁·g(n) = 7n²|   f(n) = 7n² +12n + 4  |c₂·g(n) = 23n²|
| -- | ------ | ------- | ----  |
| 1  | 7      | 22      | 23    |
| 2  | 28     | 56      | 92    |
| 3  | 63     | 103     | 207   |
| 4  | 112    | 164     | 368   |
| 5  | 175    | 239     | 575   |
| 6  | 252    | 328     | 828   |
| 7  | 343    | 431     | 1127  |
| 8  | 448    | 548     | 1472  |


Com c1 = 7, c2 = 23 e n0 = 1, vale c1·g(n) ≤ f(n) ≤ c2·g(n), logo f(n) = Θ(n2).<br>


  - gráfico


O termo dominante é 7n2, então f(n) cresce como n2. Para n ≥ 13, vale f(n) ≤ 8n2, logo f(n) =
O(n2).<br>

  ```mermaid
  xychart-beta
      title "Gráfico Versão 2"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1472
      line "c₁·g(n)" [7,28,63,112,175,252,343,448]
      line "f(n)" [23,56,103,164,239,328,431,548]
      line "c₂·g(n)" [23, 92, 207, 368, 575, 828, 1127, 1472]
  ```

  - algoritmo

  A ideia: achar o menor elemento de v[i..n-1], trocá-lo com v[i] e chamar a função para o restante do vetor (i + 1).<br>

   
  T(n)=Θ(n2) <br>
  T(n)=Θ(n2) <br>

```c
int indiceMenor(int v[], int i, int n) {
int menor = i;
for (int j = i + 1; j < n; j++)
if (v[j] < v[menor])
menor = j;
return menor;
}
void selecaoRec(int v[], int i, int n) {
if (i >= n - 1)
// caso base
return;
int menor = indiceMenor(v, i, n);
int aux = v[i];
v[i] = v[menor];
v[menor] = aux;
selecaoRec(v, i + 1, n);
// chamada recursiva
}
// uso: selecaoRec(v, 0, n);
```



  Tempo de execução: 0.000004 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 3
  - descrição

  Retirar a condição j > i do if , Como o segundo for já começa em i + 1, essa condição se torna desnecessária. Basta usar if (v[j] < v[menor]).<br>

  - código:
  
  ```c
  void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int menor = i;
    for (int j = i + 1; j < n; j++) {
      if ( v[j] < v[menor]) {
        menor = j;
      }
    }
    int aux = v[i];
    v[i] = v[menor];
    v[menor] = aux;
  }
  }
  ```

  - constantes

| Primitiva | Classif. |
| :--- | :--- |
| C1 i=0 | 1 |
| C2 i<n | n+1 |
| C3 i++ | n |
| C4 menor=i | n |
| C5 j=i | n |
| C6 +1 | n |
| C7 j<n | N²+n |
| C8 j++ | n² |
| C9 v[j] | n² |
| C10 < | n² |
| C11 v[menor] | n² |
| C12 menor=j | n² |
| C13 aux= | n |
| C14 v[i] | n |
| C15 v[i] | n |
| C16 = | n |
| C17 v[menor] | n |
| C18 v[menor] | n |
| C19 =aux | n |

F(n):6n2+13n+2<br>

  - tabela

| n | c₁·g(n) (6n²) | f(n) (6n² + 13n + 2) | c₂·g(n) (21n²) |
|---|---|---|---|
| 1 | 6 | 21 | 21 |
| 2 | 24 | 52 | 84 |
| 3 | 54 | 95 | 189 |
| 4 | 96 | 150 | 336 |
| 5 | 150 | 217 | 525 |
| 6 | 216 | 296 | 756 |
| 7 | 294 | 387 | 1029 |
| 8 | 384 | 490 | 1344 |



- gráfico das tres curvas
  ```mermaid
  xychart-beta
      title "Gráfico Vesão 3"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1344
      line "c₁·g(n)" [6,24,54,96,150,216,294,384]
      line "f(n)" [21,52,95,150,217,196,387,490]
      line "c₂·g(n)" [21,84,189,336,525,756,1029,1344]
    ```

  - algoritmo

  ```c
  #include <stdio.h>

  int fibonacci(int n) {
      // Caso base: F(0) = 0, F(1) = 1
      if (n <= 1) {
          return n;
      }
      // Passo recursivo: F(n) = F(n-1) + F(n-2)
      return fibonacci(n - 1) + fibonacci(n - 2);
  }

  int main() {
      int n = 10;
      printf("Fibonacci de %d = %d\n", n, fibonacci(n));
      return 0;
  }
  ```

  Agrupando:

    Termos n²: C7(n²) + C8 + C9 + C10 + C11 + C12 = 6n²<br>

    Termos n: C2(n) + C3 + C4 + C5 + C6 + C7(n) + C13 + C14 + C15 + C16 + C17 + C18 + C19 = 13n<br>

    Constantes: C1 + C2(1) = 2<br>

    T(n) = 6n² + 13n + 2<br>


  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 4

  - descrição

  adicionamos if (menor != i) antes da troca. Benefício: evita trocas desnecessárias quando o menor elemento já está na posição correta, melhorando um pouco o desempenho do algoritmo.<br>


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

    if (menor != i) {
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
    }
  }
  }
  ```

  - constantes

| Primitivas | Classif. |
| :--- | :--- |
| c1 `i = 0` | 1 |
| c2 `n - 1` | n + 1 |
| c3 `i < n - 1` | n + 1 |
| c4 `i++` | n |
| c5 `menor = i` | n |
| c6 `i + 1` | n |
| c7 `j =` | n |
| c8 `j < n` | n² + n |
| c9 `j++` | n² |
| c10 `v[j]` | n² |
| c11 `<` | n² |
| c12 `v[menor]` | n² |
| c13 `menor = j` | n² |
| c14 `menor != i` | n |
| c15 `aux =` | n |
| c16 `v[i]` | n |
| c17 `v[j]` | n |
| c18 `=` | n |
| c19 `v[menor]` | n |
| c20 `v[menor]` | n |
| c21 `=` | n |

F(n) = 6n2 + 15n + 3 <br>

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 6 | 24 | 24 |
| 2 | 24 | 57 | 96 |
| 3 | 54 | 102 | 216 |
| 4 | 96 | 159 | 384 |
| 5 | 150 | 228 | 600 |
| 6 | 216 | 309 | 864 |
| 7 | 294 | 402 | 1176 |
| 8 | 384 | 507 | 1536 |


  - gráfico

```mermaid
  xychart-beta
      title "Gráfico Versão 4"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1536
      line "c₁·g(n)" [6,24,54,96,150,216,294,384]
      line "f(n)" [24,57,102,159,228,309,402,507]
      line "c₂·g(n)" [24,96,216,384,600,864,1176,1536]
```

  - algoritmo

  ```c
  int fib(int n) {
    if (n <= 1) {                       // c1
        return n;                       // c2
    }
    return fib(n - 1) + fib(n - 2);     // c3 + T(n-1) + T(n-2)
  }
  ```

  T(0)=T(1)=c

  T(n)=T(n−1)+T(n−2)+c,n≥2T(n)=T(n−1)+T(n−2)+c,n≥2


  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 5

  - descrição

  mantém o menor valor encontrado em uma variável local, evitando leituras repetidas de v[menor].a melhoria pode ser pequena, pois compiladores modernos já conseguem otimizar esse tipo de acesso.<br> 


  - código:
  ```c
  void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int menor = i;
    int valorMenor = v[menor];

    for (int j = i + 1; j < n; j++) {
      if (v[j] < valorMenor) {
        menor = j;
        valorMenor = v[j];
      }
    }

    if (menor != i) {
      int aux = v[i];
      v[i] = v[menor];
      v[menor] = aux;
    }
  }
  }
  ```
  - constantes

  | Primitivas | Classif. |
| :--- | :--- |
| c1 i = 0 | 1 |
| c2 n - 1 | n + 1 |
| c3 i < n - 1 | n + 1 |
| c4 i++ | n |
| c5 menor = i | n |
| c6 valorMenor = | n |
| c7 v[menor] | n |
| c8 i + 1 | n |
| c9 j = | n |
| c10 j < n | n² + n |
| c11 j++ | n² |
| c12 v[j] | n² |
| c13 < | n² |
| c14 menor = j | n² |
| c15 valorMenor = | n² |
| c16 v[j] | n² |
| c17 menor != i | n |
| c18 aux = | n |
| c19 v[i] | n |
| c20 v[i] | n |
| c21 = | n |
| c22 v[menor] | n |
| c23 v[menor] | n |
| c24 = | n |

  - tabela

F(n) = 7n2 + 17n + 3

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 7 | 27 | 27 |
| 2 | 28 | 65 | 108 |
| 3 | 63 | 117 | 243 |
| 4 | 112 | 183 | 432 |
| 5 | 175 | 263 | 675 |
| 6 | 252 | 357 | 972 |
| 7 | 343 | 465 | 1323 |
| 8 | 448 | 587 | 1728 |


  - gráfico

  ```mermaid
  xychart-beta
      title "Gráfico Versão 5"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1728
      line "c₁·g(n)" [7,28,63,112,175,252,343,448]
      line "f(n)" [27,65,117,183,263,357,465,587]
      line "c₂·g(n)" [27,108,243,432,675,972,1323,1728]
  ```

  - algoritmo

  ```c
  void selectionSort(int v[], int n) {
    int i, j, menor, valorMenor, aux;

    for (i = 0; i < n - 1; i++) {        // c2, c3, c4
        menor = i;                        // c5
        valorMenor = v[menor];            // c6, c7
        for (j = i + 1; j < n; j++) {     // c8, c9, c10, c11
            if (v[j] < valorMenor) {      // c12, c13
                menor = j;                // c14
                valorMenor = v[j];        // c15, c16
            }
        }
        if (menor != i) {                 // c17
            aux = v[i];                   // c18, c19
            v[i] = v[menor];              // c20, c21, c22
            v[menor] = aux;               // c23, c24
        }
    }
  }
  ```


  F(n)=6n2+n2+14n+2n+n+1+2=7n2+17n+3

  F(n)=7n2+17n+3F(n)=7n2+17n+3

  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 6
  
  - descrição

  Armazenamos v[j] na variável atual, evitando consultar o vetor repetidamente na comparação. Utilizamos valorMenor diretamente na troca, evitando uma nova leitura de v[menor]. a alteração pode reduzir alguns acessos à memória <br>

  - código:
  ```c
  void selecao(int v[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int menor = i;
    int valorMenor = v[i];

    for (int j = i + 1; j < n; j++) {
      int atual = v[j];

      if (atual < valorMenor) {
        menor = j;
        valorMenor = atual;
      }
    }

    if (menor != i) {
      int aux = v[i];
      v[i] = valorMenor;
      v[menor] = aux;
    }
  }
  }
  ```
  - constantes


  | Primitiva | Classif. |
| :--- | :--- |
| C1 `i=` | 1 |
| C2 `i<` | n+1 |
| C3 `i++` | n |
| C4 `menor=` | n |
| C5 `valormenor=` | n |
| C6 `v[i]` | n |
| C7 `j=` | n |
| C8 `+1` | n |
| C9 `j<` | N²+n |
| C10 `j++` | n² |
| C11 `atual=` | n² |
| C12 `v[j]` | n² |
| C13 `atual<` | n² |
| C14 `menor=` | n² |
| C15 `valormenor=` | n² |
| C16 `menor !=` | n |
| C17 `aux=` | n |
| C18 `v[i]` | n |
| C19 `v[j]` | n |
| C20 `=` | n |
| C21 `V[menor]` | n |
| C22 `=` | n |


F(n):7n2+15n+2

  - tabela

| n | c₁·g(n) | f(n) | c₂·g(n) |
|---|---|---|---|
| 1 | 24 | 7 | 24 |
| 2 | 60 | 28 | 96 |
| 3 | 110 | 63 | 216 |
| 4 | 174 | 112 | 384 |
| 5 | 252 | 175 | 600 |
| 6 | 344 | 252 | 864 |
| 7 | 450 | 343 | 1176 |
| 8 | 570 | 448 | 1536 |

  - gráfico
```mermaid
  xychart-beta
      title "Gráfico Versão 6"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1536
      line "c₁·g(n)" [24,60,110,174,252,344,450,570]
      line "f(n)" [7,28,63,112,175,252,343,448]
      line "c₂·g(n)" [24,96,216,384,600,864,1176,1536]
```

  - algoritmo

  ```c
  #include <stdio.h>

    void selectionSort(int v[], int n) {
        int i, j, menor, valormenor, atual, aux;

        for (i = 0; i < n; i++) {              // C1 (i=) : 1
                                                // C2 (i<) : n+1
                                                // C3 (i++): n
            menor = i;                          // C4 (menor=) : n
            valormenor = v[i];                  // C5 (valormenor=) + C6 (v[i]) : n + n

            for (j = i + 1; j < n; j++) {       // C7 (j=)   : n
                                                // C8 (+1)   : n
                                                // C9 (j<)   : n² + n
                                                // C10 (j++) : n²
                atual = v[j];                   // C11 (atual=) + C12 (v[j]) : n² + n²

                if (atual < valormenor) {       // C13 (atual<) : n²
                    menor = j;                  // C14 (menor=) : n²
                    valormenor = atual;         // C15 (valormenor=) : n²
                }
            }

            if (menor != i) {                   // C16 (menor !=) : n
                aux = v[i];                     // C17 (aux=) + C18 (v[i]) : n + n
                v[i] = v[menor];                // C19 (v[j]) + C20 (=) : n + n
                v[menor] = aux;                 // C21 (V[menor]) + C22 (=) : n + n
            }
        }
    }

    int main(void) {
        int v[] = {5, 3, 8, 1, 9, 2, 7, 4, 6, 0};
        int n = sizeof(v) / sizeof(v[0]);

        selectionSort(v, n);

        printf("Vetor ordenado: ");
        for (int k = 0; k < n; k++)
            printf("%d ", v[k]);
        printf("\n");

        return 0;
    }
  ```

  T(n)=(2n+2)+3n+(2n2+3n)+2n2+3n2+7n
  T(n)=(2+2+3)n2+(2+3+3+7)n+2
  T(n)=(2+2+3)n2+(2+3+3+7)n+2
  T(n)=7n2+15n+2
  T(n)=7n2+15n+2

  Tempo de execução: 0.000004 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Conclusão

- análise das refatorações

```mermaid
  xychart-beta
      title "Gráfico de tempo de execução"
      x-axis [v0,v1,v2,v3,v4,v5,v6]
      y-axis "resultados" 0 --> 0.000010
      line "Tempo de Execução" [0.000006,0.000005,0.000004,0.000003,0.000003,0.000003,0.000004]
```

Podemos observar através do gráfico que o tempo de execução foi diminuído gradualmente sem quedas bruscas de uma versão para outra, o resultado apresentado confirma que as alterações nas constantes do código melhoraram a performance do mesmo. mesmo após um leve aumento na última refatoração o tempo de execução foi ao final diminuído em aproximadamente 30%. Mesmo com as limitações impostaspela linguagem pudemos alcançar resultados expressivos<br>
