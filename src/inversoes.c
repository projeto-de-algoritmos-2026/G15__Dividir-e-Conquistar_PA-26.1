#include <stdlib.h>
#include "inversoes.h"

static long merge_conta(float arr[], float temp[], int esq, int meio, int dir) {
    int i = esq;
    int j = meio + 1;
    int k = esq;
    long inv = 0;

    while (i <= meio && j <= dir) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            inv += (meio - i + 1);
            temp[k++] = arr[j++];
        }
    }

    while (i <= meio)
        temp[k++] = arr[i++];
    while (j <= dir)
        temp[k++] = arr[j++];

    for (i = esq; i <= dir; i++)
        arr[i] = temp[i];

    return inv;
}

static long mergesort_inversoes(float arr[], float temp[], int esq, int dir) {
    long inv = 0;
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        inv += mergesort_inversoes(arr, temp, esq, meio);
        inv += mergesort_inversoes(arr, temp, meio + 1, dir);
        inv += merge_conta(arr, temp, esq, meio, dir);
    }
    return inv;
}

long contar_inversoes(float notas[], int n) {
    float *copia = (float *)malloc(n * sizeof(float));
    float *temp = (float *)malloc(n * sizeof(float));
    long resultado;
    int i;

    for (i = 0; i < n; i++)
        copia[i] = notas[i];

    resultado = mergesort_inversoes(copia, temp, 0, n - 1);

    free(copia);
    free(temp);
    return resultado;
}
