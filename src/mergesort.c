#include "mergesort.h"
#include <stdlib.h>

static long merge(Aluno arr[], int esq, int meio, int dir) {
    int n1 = meio - esq + 1;
    int n2 = dir - meio;
    long comparacoes = 0;
    int i, j, k;

    Aluno *L = (Aluno *)malloc(n1 * sizeof(Aluno));
    Aluno *R = (Aluno *)malloc(n2 * sizeof(Aluno));

    for (i = 0; i < n1; i++)
        copiar_aluno(&L[i], &arr[esq + i]);
    for (j = 0; j < n2; j++)
        copiar_aluno(&R[j], &arr[meio + 1 + j]);

    i = 0;
    j = 0;
    k = esq;

    while (i < n1 && j < n2) {
        comparacoes++;
        if (L[i].media >= R[j].media) {
            copiar_aluno(&arr[k], &L[i]);
            i++;
        } else {
            copiar_aluno(&arr[k], &R[j]);
            j++;
        }
        k++;
    }

    while (i < n1) {
        copiar_aluno(&arr[k], &L[i]);
        i++;
        k++;
    }
    while (j < n2) {
        copiar_aluno(&arr[k], &R[j]);
        j++;
        k++;
    }

    free(L);
    free(R);
    return comparacoes;
}

static long mergesort_rec(Aluno arr[], int esq, int dir) {
    long comparacoes = 0;
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        comparacoes += mergesort_rec(arr, esq, meio);
        comparacoes += mergesort_rec(arr, meio + 1, dir);
        comparacoes += merge(arr, esq, meio, dir);
    }
    return comparacoes;
}

long mergesort_ranking(Aluno arr[], int n) {
    if (n <= 1)
        return 0;
    return mergesort_rec(arr, 0, n - 1);
}
