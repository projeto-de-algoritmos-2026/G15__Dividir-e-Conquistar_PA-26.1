#ifndef ALUNO_H
#define ALUNO_H

#define MAX_ALUNOS 50
#define MAX_NOTAS 10
#define MAX_NOME 51

typedef struct {
    char nome[MAX_NOME];
    float notas[MAX_NOTAS];
    int qtd_notas;
    float media;
} Aluno;

void calcular_media(Aluno *aluno);
void imprimir_aluno(Aluno *aluno, int posicao);
void copiar_aluno(Aluno *dest, Aluno *src);

#endif
