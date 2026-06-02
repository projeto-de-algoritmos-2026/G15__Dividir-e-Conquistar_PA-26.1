#include "selecao.h"
#include <stdlib.h>

static void trocar(Aluno *a, Aluno *b) {
    Aluno temp = *a;
    *a = *b;
    *b = temp;
}

static void ordenar_grupo_5(Aluno *vetor, int n) {
    int i, j;
    for (i = 1; i < n; i++) {
        Aluno chave = vetor[i];
        j = i - 1;
        while (j >= 0 && vetor[j].media < chave.media) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
}

static Aluno selecao_k_esimo(Aluno *vetor, int n, int k) {
    if (n <= 5) {
        ordenar_grupo_5(vetor, n);
        return vetor[k - 1];
    }

    int num_grupos = (n + 4) / 5;
    Aluno *medianas = (Aluno *)malloc(num_grupos * sizeof(Aluno));

    for (int i = 0; i < num_grupos; i++) {
        int inicio = i * 5;
        int tamanho_grupo = (inicio + 5 <= n) ? 5 : (n - inicio);
        ordenar_grupo_5(vetor + inicio, tamanho_grupo);
        medianas[i] = vetor[inicio + tamanho_grupo / 2];
    }

    Aluno pivo = selecao_k_esimo(medianas, num_grupos, num_grupos / 2 + 1);
    free(medianas);

    int pos_pivo = 0;
    for (int i = 0; i < n; i++) {
        if (vetor[i].media == pivo.media) {
            pos_pivo = i;
            break;
        }
    }
    trocar(&vetor[pos_pivo], &vetor[n - 1]);

    int i = -1;
    for (int j = 0; j < n - 1; j++) {
        if (vetor[j].media >= pivo.media) {
            i++;
            trocar(&vetor[i], &vetor[j]);
        }
    }
    trocar(&vetor[i + 1], &vetor[n - 1]);
    int pos_definitiva_pivo = i + 1;

    if (k - 1 == pos_definitiva_pivo) {
        return vetor[pos_definitiva_pivo];
    } else if (k - 1 < pos_definitiva_pivo) {
        return selecao_k_esimo(vetor, pos_definitiva_pivo, k);
    } else {
        return selecao_k_esimo(vetor + pos_definitiva_pivo + 1,
                               n - pos_definitiva_pivo - 1,
                               k - pos_definitiva_pivo - 1);
    }
}

Aluno encontrar_top_k(Aluno *vetor, int tamanho, int k) {
    if (k < 1)
        k = 1;
    if (k > tamanho)
        k = tamanho;
    return selecao_k_esimo(vetor, tamanho, k);
}
