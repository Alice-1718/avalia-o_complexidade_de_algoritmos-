/* Teste de equivalência: todas as versões devem dar a mesma saída da v0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "versoes.h"

static int falhas = 0, total = 0;

static int ordenado(const int v[], int n) {
    for (int i = 1; i < n; i++) if (v[i - 1] > v[i]) return 0;
    return 1;
}

static void compara(const int entrada[], int n, const char *nome) {
    int *ref = malloc((n > 0 ? n : 1) * sizeof(int));
    int *tmp = malloc((n > 0 ? n : 1) * sizeof(int));
    memcpy(ref, entrada, n * sizeof(int));
    selecao_v0(ref, n);
    for (int k = 1; k < 7; k++) {
        memcpy(tmp, entrada, n * sizeof(int));
        VERSOES[k](tmp, n);
        total++;
        if (memcmp(ref, tmp, n * sizeof(int)) != 0 || !ordenado(tmp, n)) {
            falhas++;
            printf("FALHA: v%d no caso '%s' (n=%d)\n", k, nome, n);
        }
    }
    free(ref); free(tmp);
}

int main(void) {
    srand(12345);
    /* 1) casos de borda */
    int um[] = {7};
    int dois_a[] = {1, 2}, dois_b[] = {2, 1};
    int iguais[] = {4, 4, 4, 4, 4, 4, 4};
    int ord[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int inv[] = {8, 7, 6, 5, 4, 3, 2, 1};
    int neg[] = {-3, -1, -7, 0, -2, 5, -9};
    int extremos[] = {INT_MAX, INT_MIN, 0, INT_MAX, INT_MIN, -1, 1};
    int repetidos[] = {3, 1, 3, 1, 2, 2, 3, 1, 2};
    compara(um, 1, "1 elemento");
    compara(dois_a, 2, "2 elementos ordenados");
    compara(dois_b, 2, "2 elementos invertidos");
    compara(iguais, 7, "todos iguais");
    compara(ord, 8, "ja ordenado");
    compara(inv, 8, "ordem inversa");
    compara(neg, 7, "negativos");
    compara(extremos, 7, "INT_MIN/INT_MAX");
    compara(repetidos, 9, "repetidos");
    compara(um, 0, "vetor vazio");
    int casos_borda = total;

    /* 2) 2000 vetores aleatórios (tamanhos 1..80, valores entre -50 e 50 para ter repetidos) */
    int aleatorios = 0;
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rand() % 80;
        int v[80];
        for (int i = 0; i < n; i++) v[i] = rand() % 101 - 50;
        compara(v, n, "aleatorio");
        aleatorios++;
    }
    /* 3) alguns vetores maiores */
    for (int t = 0; t < 20; t++) {
        int n = 500 + rand() % 500;
        int *v = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) v[i] = rand() - RAND_MAX / 2;
        compara(v, n, "aleatorio grande");
        free(v);
    }
    printf("Casos de borda: %d comparações | aleatórios: %d vetores (+20 grandes) x 6 versões\n",
           casos_borda, aleatorios);
    printf("Total de comparações com a v0: %d | falhas: %d\n", total, falhas);
    printf(falhas == 0 ? "RESULTADO: TODAS AS VERSÕES EQUIVALENTES À V0\n" : "RESULTADO: HÁ FALHAS\n");
    return falhas != 0;
}
