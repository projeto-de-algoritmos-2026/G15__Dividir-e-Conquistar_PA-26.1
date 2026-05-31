#include <stdio.h>
#include <string.h>
#include "aluno.h"

void calcular_media(Aluno *aluno) {
    float soma = 0.0;
    int i;
    for (i = 0; i < aluno->qtd_notas; i++) {
        soma += aluno->notas[i];
    }
    aluno->media = soma / aluno->qtd_notas;
}

void imprimir_aluno(Aluno *aluno, int posicao) {
    int i;
    if (posicao > 0) {
        printf("  %2d. %-20s | Notas: ", posicao, aluno->nome);
    } else {
        printf("  %-20s | Notas: ", aluno->nome);
    }
    for (i = 0; i < aluno->qtd_notas; i++) {
        printf("%.1f", aluno->notas[i]);
        if (i < aluno->qtd_notas - 1) printf(", ");
    }
    printf(" | Media: %.2f\n", aluno->media);
}

void copiar_aluno(Aluno *dest, Aluno *src) {
    memcpy(dest, src, sizeof(Aluno));
}
