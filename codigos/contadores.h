/* Versões instrumentadas: C soma as primitivas pela regra da disciplina.
   Contagem pessimista: o corpo do if é sempre cobrado (regra "no if, conte o pior caso"). */
#ifndef CONTADORES_H
#define CONTADORES_H

static long cont_v0(int v[], int n) {
    long C = 0;
    C += 1;                                              /* i = 0 */
    for (int i = 0; (C += 1, i < n); (C += 1, i++)) {    /* i < n ; i++ */
        int menor = i;   C += 1;                         /* menor = i */
        C += 1;                                          /* j = 0 */
        for (int j = 0; (C += 1, j < n); (C += 1, j++)) {
            C += 5 + 1;  /* j>i, &&, v[j], v[menor], <  +  menor = j (pior caso) */
            if (j > i && v[j] < v[menor]) { menor = j; }
        }
        C += 2 + 3 + 2;                                  /* troca: aux, v[i]=v[menor], v[menor]=aux */
        int aux = v[i]; v[i] = v[menor]; v[menor] = aux;
    }
    return C;
}

static long cont_v1(int v[], int n) {
    long C = 0;
    C += 1;
    for (int i = 0; (C += 2, i < n - 1); (C += 1, i++)) { /* n - 1 e < em cada teste */
        int menor = i;   C += 1;
        C += 1;
        for (int j = 0; (C += 1, j < n); (C += 1, j++)) {
            C += 5 + 1;
            if (j > i && v[j] < v[menor]) { menor = j; }
        }
        C += 2 + 3 + 2;
        int aux = v[i]; v[i] = v[menor]; v[menor] = aux;
    }
    return C;
}

static long cont_v2(int v[], int n) {
    long C = 0;
    C += 1;
    for (int i = 0; (C += 2, i < n - 1); (C += 1, i++)) {
        int menor = i;   C += 1;
        C += 2;                                          /* j = i + 1 */
        for (int j = i + 1; (C += 1, j < n); (C += 1, j++)) {
            C += 5 + 1;
            if (j > i && v[j] < v[menor]) { menor = j; }
        }
        C += 2 + 3 + 2;
        int aux = v[i]; v[i] = v[menor]; v[menor] = aux;
    }
    return C;
}

static long cont_v3(int v[], int n) {
    long C = 0;
    C += 1;
    for (int i = 0; (C += 2, i < n - 1); (C += 1, i++)) {
        int menor = i;   C += 1;
        C += 2;
        for (int j = i + 1; (C += 1, j < n); (C += 1, j++)) {
            C += 3 + 1;                                  /* v[j], v[menor], <  +  menor = j */
            if (v[j] < v[menor]) { menor = j; }
        }
        C += 2 + 3 + 2;
        int aux = v[i]; v[i] = v[menor]; v[menor] = aux;
    }
    return C;
}

static long cont_v4(int v[], int n) {
    long C = 0;
    int fim = n - 1;  C += 2;                            /* fim = n - 1 */
    C += 1;
    for (int i = 0; (C += 1, i < fim); (C += 1, i++)) {
        int menor = i;   C += 1;
        C += 2;
        for (int j = i + 1; (C += 1, j < n); (C += 1, j++)) {
            C += 3 + 1;
            if (v[j] < v[menor]) { menor = j; }
        }
        C += 2 + 3 + 2;
        int aux = v[i]; v[i] = v[menor]; v[menor] = aux;
    }
    return C;
}

static long cont_v5(int v[], int n) {
    long C = 0;
    int lo = 0, hi = n - 1;  C += 1 + 2;                 /* lo = 0 ; hi = n - 1 */
    while ((C += 1, lo < hi)) {
        int min = lo, max = lo;  C += 2;
        C += 2;                                          /* j = lo + 1 */
        for (int j = lo + 1; (C += 1, j <= hi); (C += 1, j++)) {
            C += 3 + 3 + 1;                              /* pior caminho: 1o teste falso, 2o verdadeiro */
            if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
        }
        C += 7;                                          /* troca lo <-> min */
        int aux = v[lo]; v[lo] = v[min]; v[min] = aux;
        C += 1 + 1;                                      /* if (max == lo) max = min */
        if (max == lo) { max = min; }
        C += 7;                                          /* troca hi <-> max */
        aux = v[hi]; v[hi] = v[max]; v[max] = aux;
        C += 2;                                          /* lo++ ; hi-- */
        lo++; hi--;
    }
    return C;
}

static long cont_v6(int v[], int n) {
    long C = 0;
    int lo = 0, hi = n - 1;  C += 1 + 2;
    while ((C += 1, lo < hi)) {
        int min = lo, max = lo;  C += 2;
        int j = lo + 1;          C += 2;
        while ((C += 1, j < hi)) {
            C += 7;
            if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
            j++;  C += 1;
            C += 7;
            if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
            j++;  C += 1;
        }
        C += 1;                                          /* if (j == hi) */
        if (j == hi) {
            C += 7;
            if (v[j] < v[min]) { min = j; } else if (v[j] > v[max]) { max = j; }
        }
        C += 7;
        int aux = v[lo]; v[lo] = v[min]; v[min] = aux;
        C += 1 + 1;
        if (max == lo) { max = min; }
        C += 7;
        aux = v[hi]; v[hi] = v[max]; v[max] = aux;
        C += 2;
        lo++; hi--;
    }
    return C;
}

typedef long (*FuncCont)(int[], int);
static FuncCont CONTADORES[7] = {cont_v0, cont_v1, cont_v2, cont_v3, cont_v4, cont_v5, cont_v6};

#endif
