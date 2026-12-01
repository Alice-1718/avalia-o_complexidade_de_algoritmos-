/* Experimento: tempo (mediana de 5 repetições) e contador de primitivas.
   uso: ./experimento tempo   -> CSV: entrada,n,versao,mediana_ns
        ./experimento contar  -> CSV: n,versao,contador            */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "versoes.h"
#include "contadores.h"

static const int TAMANHOS[8] = {1000, 2000, 4000, 6000, 8000, 10000, 15000, 20000};
static const char *ENTRADAS[3] = {"aleatorio", "decrescente", "crescente"};
#ifndef REPS
#define REPS 5
#endif

static unsigned long long estado = 88172645463325252ULL;
static unsigned int xorshift(void) {
    estado ^= estado << 13; estado ^= estado >> 7; estado ^= estado << 17;
    return (unsigned int)(estado >> 11);
}

static void gera(int tipo, int v[], int n) {
    for (int i = 0; i < n; i++) {
        if (tipo == 0) v[i] = (int)(xorshift() % 1000000);
        else if (tipo == 1) v[i] = n - i;
        else v[i] = i + 1;
    }
}

static double agora_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e9 + t.tv_nsec;
}

static int cmp_d(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "uso: %s tempo|contar\n", argv[0]); return 1; }
    if (strcmp(argv[1], "contar") == 0) {
        printf("n,versao,contador\n");
        for (int t = 0; t < 8; t++) {
            int n = TAMANHOS[t];
            int *v = malloc(n * sizeof(int));
            gera(0, v, n);
            for (int k = 0; k < 7; k++) {
                int *c = malloc(n * sizeof(int));
                memcpy(c, v, n * sizeof(int));
                printf("%d,%d,%ld\n", n, k, CONTADORES[k](c, n));
                free(c);
            }
            free(v);
        }
        return 0;
    }
    printf("entrada,n,versao,mediana_ns\n");
    unsigned long long soma_global = 0;     /* usa o resultado para o compilador não apagar o cálculo */
    for (int e = 0; e < 3; e++) {
        for (int t = 0; t < 8; t++) {
            int n = TAMANHOS[t];
            int *orig = malloc(n * sizeof(int));
            int *trab = malloc(n * sizeof(int));
            gera(e, orig, n);
            /* repetições intercaladas entre as versões: rajadas de ruído da máquina
               se espalham por todas as versões em vez de cair só em uma */
            static double tempos[7][REPS];
            for (int r = 0; r < REPS; r++) {
                for (int k = 0; k < 7; k++) {
                    memcpy(trab, orig, n * sizeof(int));   /* cópia fora do cronômetro */
                    double t0 = agora_ns();
                    VERSOES[k](trab, n);
                    double t1 = agora_ns();
                    tempos[k][r] = t1 - t0;
                    soma_global += (unsigned long long)trab[0] + trab[n - 1] + trab[n / 2];
                }
            }
            for (int k = 0; k < 7; k++) {
                qsort(tempos[k], REPS, sizeof(double), cmp_d);
                printf("%s,%d,%d,%.0f\n", ENTRADAS[e], n, k, tempos[k][REPS / 2]);
                fflush(stdout);
            }
            free(orig); free(trab);
        }
    }
    fprintf(stderr, "checksum: %llu\n", soma_global);
    return 0;
}
