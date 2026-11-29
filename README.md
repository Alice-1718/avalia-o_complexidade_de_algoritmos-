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

  - descrição: é o código original fornecido

  - código:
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
- constantes (primitivas):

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

- tabela:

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


- gráfico das tres curvas:
  ```mermaid
  xychart-beta
      title "Gráfico"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1408
      line "c₁·g(n)" [8, 32, 72, 128, 200, 288, 392, 512]
      line "f(n)" [22, 58, 110, 178, 262, 362, 478, 610]
      line "c₂·g(n)" [22, 88, 198, 352, 550, 792, 1078, 1408]
  ```

- Algoritmo recursivo 
  (Fibonacci): a análise é a recorrência T(n), calculada na tabela, como na última aula


  Tempo de execução: 0.000006 segundos
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000 

 
# Versão 1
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
      title "Gráfico"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1408
      line "c₁·g(n)" [7,28,63,112,175,252,343,448]
      line "f(n)" [22,54,100,160,234,322,424,540]
      line "c₂·g(n)" [22, 88, 198, 352, 550, 792, 1078, 1408]
  ```


  - algorítimo recursivo

  ideia: achar o menor elemento de v[i..n-1], trocá-lo com v[i] e chamar a função para o restante do vetor
  (i + 1).<br>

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
  Relação de recorrência: T(n) = T(n − 1) + n, com T(1) = 1.<br>

  Desenrolando: T(n) = n + (n−1) + ... + 1 = n(n+1)/2, ou seja, T(n) = Θ(n ), a mesma ordem da
  versão iterativa.<br>

  Tempo de execução: 0.000005 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>
  
# Versão 2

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
      title "Gráfico"
      x-axis [1,2,3,4,5,6,7,8]
      y-axis "resultados" 0 --> 1408
      line "c₁·g(n)" [7,28,63,112,175,252,343,448]
      line "f(n)" [23,56,103,164,239,328,431,548]
      line "c₂·g(n)" [23, 92, 207, 368, 575, 828, 1127, 1472]
  ```

  - algorítmo

  A ideia: achar o menor elemento de v[i..n-1], trocá-lo com v[i] e chamar a função para o restante
do vetor (i + 1).<br>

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

Relação de recorrência: T(n) = T(n − 1) + n, com T(1) = 1.<br>
Desenrolando: T(n) = n + (n−1) + ... + 1 = n(n+1)/2, ou seja, T(n) = Θ(n2), a mesma ordem da
versão iterativa.<br>


  Tempo de execução: 0.000004 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 3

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
  - tabela
  - gráfico
  - algorítmo

  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 4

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
  - tabela
  - gráfico
  - algorítmo

  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 5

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
  - tabela
  - gráfico
  - algorítmo

  Tempo de execução: 0.000003 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# Versão 6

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
  - tabela
  - gráfico
  - algorítmo

  Tempo de execução: 0.000004 segundos <br>
  entrada : 20000, 9000, 5000, 1000, 3000, 10000, 7000, 6000 <br>
  saída (vetor ordenado): 1000 3000 5000 6000 7000 9000 10000 20000  <br>

# tabela de evolução com todos os n utilizados e os resultados de todas as refatorações

em andamento...
