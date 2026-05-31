#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include "par_proximo.h"

static long comp_global;

static float dist_euclidiana(Aluno *a, Aluno *b, int k) {
    float soma = 0.0;
    int i;
    for (i = 0; i < k; i++) {
        float diff = a->notas[i] - b->notas[i];
        soma += diff * diff;
    }
    return sqrtf(soma);
}

static int cmp_por_nota0(const void *a, const void *b) {
    Aluno *pa = (Aluno *)a;
    Aluno *pb = (Aluno *)b;
    if (pa->notas[0] < pb->notas[0]) return -1;
    if (pa->notas[0] > pb->notas[0]) return 1;
    return 0;
}

typedef struct {
    int idx1;
    int idx2;
    float dist;
} ParInfo;

static ParInfo forca_bruta(Aluno pontos[], int indices[], int n, int k) {
    ParInfo melhor;
    float d;
    int i, j;

    melhor.dist = FLT_MAX;
    melhor.idx1 = -1;
    melhor.idx2 = -1;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            comp_global++;
            d = dist_euclidiana(&pontos[indices[i]], &pontos[indices[j]], k);
            if (d < melhor.dist) {
                melhor.dist = d;
                melhor.idx1 = indices[i];
                melhor.idx2 = indices[j];
            }
        }
    }
    return melhor;
}

static ParInfo par_proximo_rec(Aluno pontos[], int indices[], int n, int k) {
    ParInfo melhor, esq_res, dir_res;
    int meio, i, j, tam_faixa;
    float delta, coord_meio;
    int *faixa;

    if (n <= 3) {
        return forca_bruta(pontos, indices, n, k);
    }

    meio = n / 2;
    coord_meio = pontos[indices[meio]].notas[0];

    esq_res = par_proximo_rec(pontos, indices, meio, k);
    dir_res = par_proximo_rec(pontos, indices + meio, n - meio, k);

    if (esq_res.dist <= dir_res.dist)
        melhor = esq_res;
    else
        melhor = dir_res;

    delta = melhor.dist;

    faixa = (int *)malloc(n * sizeof(int));
    tam_faixa = 0;

    for (i = 0; i < n; i++) {
        if (fabsf(pontos[indices[i]].notas[0] - coord_meio) < delta) {
            faixa[tam_faixa++] = indices[i];
        }
    }

    for (i = 0; i < tam_faixa; i++) {
        for (j = i + 1; j < tam_faixa && j < i + 8; j++) {
            comp_global++;
            float d = dist_euclidiana(&pontos[faixa[i]], &pontos[faixa[j]], k);
            if (d < melhor.dist) {
                melhor.dist = d;
                melhor.idx1 = faixa[i];
                melhor.idx2 = faixa[j];
            }
        }
    }

    free(faixa);
    return melhor;
}

ResultadoPar encontrar_par_mais_proximo(Aluno alunos[], int n) {
    ResultadoPar resultado;
    ParInfo info;
    int *indices;
    int i, k;
    Aluno *copia;

    resultado.idx1 = -1;
    resultado.idx2 = -1;
    resultado.distancia = -1.0;
    resultado.comparacoes = 0;

    if (n < 2) return resultado;

    k = alunos[0].qtd_notas;
    comp_global = 0;

    copia = (Aluno *)malloc(n * sizeof(Aluno));
    indices = (int *)malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        copiar_aluno(&copia[i], &alunos[i]);
    }

    qsort(copia, n, sizeof(Aluno), cmp_por_nota0);

    for (i = 0; i < n; i++)
        indices[i] = i;

    info = par_proximo_rec(copia, indices, n, k);

    /* mapear de volta para indices originais pelo nome */
    resultado.idx1 = -1;
    resultado.idx2 = -1;
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < n; j++) {
            if (strcmp(copia[info.idx1].nome, alunos[j].nome) == 0)
                resultado.idx1 = j;
            if (strcmp(copia[info.idx2].nome, alunos[j].nome) == 0)
                resultado.idx2 = j;
        }
    }

    resultado.distancia = info.dist;
    resultado.comparacoes = comp_global;

    free(copia);
    free(indices);
    return resultado;
}
