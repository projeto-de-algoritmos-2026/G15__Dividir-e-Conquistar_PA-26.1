#ifndef PAR_PROXIMO_H
#define PAR_PROXIMO_H

#include "aluno.h"

typedef struct {
    int idx1;
    int idx2;
    float distancia;
    long comparacoes;
} ResultadoPar;

ResultadoPar encontrar_par_mais_proximo(Aluno alunos[], int n);

#endif
