/* Selection Sort: versões v0 a v6 (cumulativas). Todas ordenam v[0..n-1] em ordem crescente. */
#ifndef VERSOES_H
#define VERSOES_H

/* v0: código original fornecido */
static void selecao_v0(int v[], int n) {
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

/* v1: laço externo para em n - 1 */
static void selecao_v1(int v[], int n) {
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

/* v2: laço interno começa em i + 1 */
static void selecao_v2(int v[], int n) {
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

/* v3: remove o teste redundante j > i */
static void selecao_v3(int v[], int n) {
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

/* v4: tira n - 1 de dentro do teste do laço externo (invariante) */
static void selecao_v4(int v[], int n) {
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

/* v5: seleção dupla (menor e maior na mesma passada) */
static void selecao_v5(int v[], int n) {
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

/* v6: seleção dupla com o laço interno desenrolado (2 elementos por volta) */
static void selecao_v6(int v[], int n) {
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

typedef void (*FuncSort)(int[], int);
static FuncSort VERSOES[7] = {selecao_v0, selecao_v1, selecao_v2, selecao_v3,
                              selecao_v4, selecao_v5, selecao_v6};

#endif
