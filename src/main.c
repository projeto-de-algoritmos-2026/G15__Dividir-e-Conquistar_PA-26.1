#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"
#include "mergesort.h"
#include "inversoes.h"
#include "par_proximo.h"
#include "selecao.h"

static Aluno turma[MAX_ALUNOS];
static int total_alunos = 0;

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void cadastrar_aluno(void) {
    Aluno novo;
    int i, qtd;
    float nota;

    if (total_alunos >= MAX_ALUNOS) {
        printf("\n  Limite de %d alunos atingido.\n", MAX_ALUNOS);
        return;
    }

    printf("\n  Nome do aluno: ");
    if (fgets(novo.nome, MAX_NOME, stdin) == NULL) return;
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    if (strlen(novo.nome) == 0) {
        printf("  Nome nao pode ser vazio.\n");
        return;
    }

    printf("  Quantidade de notas (2 a %d): ", MAX_NOTAS);
    if (scanf("%d", &qtd) != 1 || qtd < 2 || qtd > MAX_NOTAS) {
        printf("  Valor invalido.\n");
        limpar_buffer();
        return;
    }
    limpar_buffer();

    novo.qtd_notas = qtd;

    for (i = 0; i < qtd; i++) {
        printf("  Nota %d: ", i + 1);
        if (scanf("%f", &nota) != 1 || nota < 0.0 || nota > 10.0) {
            printf("  Nota invalida (deve ser entre 0.0 e 10.0).\n");
            limpar_buffer();
            return;
        }
        novo.notas[i] = nota;
    }
    limpar_buffer();

    calcular_media(&novo);
    copiar_aluno(&turma[total_alunos], &novo);
    total_alunos++;

    printf("\n  Aluno \"%s\" cadastrado com sucesso! (Total: %d)\n", novo.nome, total_alunos);
}

static void listar_alunos(void) {
    int i;
    if (total_alunos == 0) {
        printf("\n  Nenhum aluno cadastrado.\n");
        return;
    }
    printf("\n  === ALUNOS CADASTRADOS ===\n\n");
    for (i = 0; i < total_alunos; i++) {
        imprimir_aluno(&turma[i], i + 1);
    }
    printf("\n  Total: %d aluno(s)\n", total_alunos);
}

static void ranking_mergesort(void) {
    Aluno *copia;
    long comparacoes;
    int i;

    if (total_alunos == 0) {
        printf("\n  Nenhum aluno cadastrado.\n");
        return;
    }

    copia = (Aluno *)malloc(total_alunos * sizeof(Aluno));
    for (i = 0; i < total_alunos; i++)
        copiar_aluno(&copia[i], &turma[i]);

    comparacoes = mergesort_ranking(copia, total_alunos);

    printf("\n  === RANKING POR MEDIA (Mergesort) ===\n\n");
    for (i = 0; i < total_alunos; i++) {
        printf("  %2d. %-20s  Media: %.2f\n", i + 1, copia[i].nome, copia[i].media);
    }
    printf("\n  Comparacoes realizadas pelo Mergesort: %ld\n", comparacoes);

    free(copia);
}

static void analise_consistencia(void) {
    int i;
    long inv;
    const char *classe;

    typedef struct {
        char nome[MAX_NOME];
        long inversoes;
    } InfoInv;

    InfoInv *info;
    InfoInv temp_inv;
    int j;

    if (total_alunos == 0) {
        printf("\n  Nenhum aluno cadastrado.\n");
        return;
    }

    info = (InfoInv *)malloc(total_alunos * sizeof(InfoInv));

    for (i = 0; i < total_alunos; i++) {
        inv = contar_inversoes(turma[i].notas, turma[i].qtd_notas);
        strcpy(info[i].nome, turma[i].nome);
        info[i].inversoes = inv;
    }

    /* ordena por inversoes decrescente (insertion sort simples, n pequeno) */
    for (i = 1; i < total_alunos; i++) {
        temp_inv = info[i];
        j = i - 1;
        while (j >= 0 && info[j].inversoes < temp_inv.inversoes) {
            info[j + 1] = info[j];
            j--;
        }
        info[j + 1] = temp_inv;
    }

    printf("\n  === ANALISE DE CONSISTENCIA (Contagem de Inversoes) ===\n");
    printf("  (Uma inversao ocorre quando uma nota anterior e maior que uma posterior,\n");
    printf("   indicando queda de desempenho ao longo do semestre)\n\n");
    printf("  %-20s | Inversoes | Classificacao\n", "Aluno");
    printf("  --------------------+-----------+--------------\n");

    for (i = 0; i < total_alunos; i++) {
        if (info[i].inversoes <= 1)
            classe = "Consistente";
        else if (info[i].inversoes <= 3)
            classe = "Moderado";
        else
            classe = "Irregular";

        printf("  %-20s | %5ld     | %s\n", info[i].nome, info[i].inversoes, classe);
    }

    printf("\n  Algoritmo: Contagem de inversoes via Mergesort modificado (O(n log n))\n");

    free(info);
}

static void par_mais_similar(void) {
    ResultadoPar res;
    int i, k;

    if (total_alunos < 2) {
        printf("\n  Necessario pelo menos 2 alunos para essa analise.\n");
        return;
    }

    /* verificar se todos tem a mesma qtd de notas */
    k = turma[0].qtd_notas;
    for (i = 1; i < total_alunos; i++) {
        if (turma[i].qtd_notas != k) {
            printf("\n  Erro: todos os alunos devem ter a mesma quantidade de notas.\n");
            printf("  \"%s\" tem %d notas, mas \"%s\" tem %d.\n",
                   turma[0].nome, k, turma[i].nome, turma[i].qtd_notas);
            return;
        }
    }

    res = encontrar_par_mais_proximo(turma, total_alunos);

    if (res.idx1 < 0 || res.idx2 < 0) {
        printf("\n  Erro ao calcular par mais proximo.\n");
        return;
    }

    printf("\n  === PAR DE ALUNOS MAIS SIMILARES (Par de Pontos mais Proximos) ===\n\n");
    printf("  Aluno 1: %s\n", turma[res.idx1].nome);
    printf("    Notas: ");
    for (i = 0; i < turma[res.idx1].qtd_notas; i++) {
        printf("%.1f", turma[res.idx1].notas[i]);
        if (i < turma[res.idx1].qtd_notas - 1) printf(", ");
    }
    printf("\n\n");

    printf("  Aluno 2: %s\n", turma[res.idx2].nome);
    printf("    Notas: ");
    for (i = 0; i < turma[res.idx2].qtd_notas; i++) {
        printf("%.1f", turma[res.idx2].notas[i]);
        if (i < turma[res.idx2].qtd_notas - 1) printf(", ");
    }
    printf("\n\n");

    printf("  Distancia euclidiana: %.4f\n", res.distancia);
    printf("  Comparacoes de distancia realizadas: %ld\n", res.comparacoes);
    printf("\n  Algoritmo: Par de Pontos mais Proximos com D&C (O(n log n))\n");
    printf("  Espaco: R^%d (cada nota e uma dimensao)\n", k);
}

static void carregar_exemplo(void) {
    char resp;

    if (total_alunos > 0) {
        printf("\n  Ja existem %d aluno(s) cadastrado(s). Sobrescrever? (s/n): ", total_alunos);
        scanf("%c", &resp);
        limpar_buffer();
        if (resp != 's' && resp != 'S') {
            printf("  Operacao cancelada.\n");
            return;
        }
    }

    total_alunos = 0;

    /* 10 alunos com 4 notas cada */
    strcpy(turma[0].nome, "Ana Silva");
    turma[0].notas[0] = 7.5; turma[0].notas[1] = 8.0;
    turma[0].notas[2] = 8.5; turma[0].notas[3] = 9.0;
    turma[0].qtd_notas = 4;

    strcpy(turma[1].nome, "Bruno Costa");
    turma[1].notas[0] = 6.0; turma[1].notas[1] = 5.5;
    turma[1].notas[2] = 7.0; turma[1].notas[3] = 4.5;
    turma[1].qtd_notas = 4;

    strcpy(turma[2].nome, "Carla Mendes");
    turma[2].notas[0] = 9.0; turma[2].notas[1] = 9.5;
    turma[2].notas[2] = 8.5; turma[2].notas[3] = 9.0;
    turma[2].qtd_notas = 4;

    strcpy(turma[3].nome, "Diego Rocha");
    turma[3].notas[0] = 5.0; turma[3].notas[1] = 6.5;
    turma[3].notas[2] = 7.0; turma[3].notas[3] = 7.5;
    turma[3].qtd_notas = 4;

    strcpy(turma[4].nome, "Elena Souza");
    turma[4].notas[0] = 8.0; turma[4].notas[1] = 7.5;
    turma[4].notas[2] = 8.0; turma[4].notas[3] = 7.0;
    turma[4].qtd_notas = 4;

    strcpy(turma[5].nome, "Felipe Araujo");
    turma[5].notas[0] = 4.0; turma[5].notas[1] = 5.0;
    turma[5].notas[2] = 4.5; turma[5].notas[3] = 6.0;
    turma[5].qtd_notas = 4;

    strcpy(turma[6].nome, "Giovana Lima");
    turma[6].notas[0] = 7.0; turma[6].notas[1] = 7.5;
    turma[6].notas[2] = 8.0; turma[6].notas[3] = 8.5;
    turma[6].qtd_notas = 4;

    strcpy(turma[7].nome, "Henrique Dias");
    turma[7].notas[0] = 9.5; turma[7].notas[1] = 8.0;
    turma[7].notas[2] = 6.5; turma[7].notas[3] = 5.0;
    turma[7].qtd_notas = 4;

    strcpy(turma[8].nome, "Isabela Nunes");
    turma[8].notas[0] = 7.5; turma[8].notas[1] = 8.0;
    turma[8].notas[2] = 8.0; turma[8].notas[3] = 9.0;
    turma[8].qtd_notas = 4;

    strcpy(turma[9].nome, "Joao Pedro");
    turma[9].notas[0] = 6.0; turma[9].notas[1] = 6.0;
    turma[9].notas[2] = 5.5; turma[9].notas[3] = 5.0;
    turma[9].qtd_notas = 4;

    int i;
    for (i = 0; i < 10; i++)
        calcular_media(&turma[i]);

    total_alunos = 10;
    printf("\n  Dados de exemplo carregados: 10 alunos com 4 notas cada.\n");
}

static void top_k_alunos(void) {
    int k, i;
    Aluno *copia;

    if (total_alunos == 0) {
        printf("\n  Nenhum aluno cadastrado.\n");
        return;
    }

    printf("\n  === TOP K ALUNOS (Nota de Corte) ===\n");
    printf("\n  Digite o numero de vagas (K): ");
    
    if (scanf("%d", &k) != 1) {
        printf("  Valor invalido.\n");
        limpar_buffer();
        return;
    }
    limpar_buffer();

    if (k < 1 || k > total_alunos) {
        printf("\n  Erro: K deve estar entre 1 e %d (total de alunos cadastrados).\n", total_alunos);
        return;
    }

    copia = (Aluno *)malloc(total_alunos * sizeof(Aluno));
    for (i = 0; i < total_alunos; i++)
        copiar_aluno(&copia[i], &turma[i]);

    Aluno aluno_corte = encontrar_top_k(copia, total_alunos, k);

    printf("\n  -> A nota de corte (mediana das medianas) foi: %.2f (Aluno: %s)\n", aluno_corte.media, aluno_corte.nome);
    printf("\n  === LISTA DE APROVADOS (Top %d) ===\n\n", k);
    
    // Como a função partiu o array, os 'k' primeiros já são os Top K 
    // (não necessariamente ordenados entre si, mas eles são os K melhores)
    for (i = 0; i < k; i++) {
        printf("  - %-20s  Media: %.2f\n", copia[i].nome, copia[i].media);
    }
    
    printf("\n  Algoritmo: Mediana das Medianas (O(n))\n");

    free(copia);
}

static void exibir_menu(void) {
    printf("\n");
    printf("  =========================================\n");
    printf("   ANALISADOR DE DESEMPENHO ACADEMICO\n");
    printf("   Dividir e Conquistar - G15 PA 26.1\n");
    printf("  =========================================\n");
    printf("\n");
    printf("  [1] Cadastrar aluno\n");
    printf("  [2] Listar alunos\n");
    printf("  [3] Ranking por media (Mergesort)\n");
    printf("  [4] Analise de consistencia (Inversoes)\n");
    printf("  [5] Par de alunos mais similar (Par Proximo)\n");
    printf("  [6] Top K Alunos / Nota de Corte (Mediana das Medianas)\n");
    printf("  [7] Carregar dados de exemplo\n");
    printf("  [0] Sair\n");
    printf("\n");
    printf("  Opcao: ");
}

int main(void) {
    int opcao;

    while (1) {
        exibir_menu();

        if (scanf("%d", &opcao) != 1) {
            printf("\n  Entrada invalida. Digite um numero.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();
switch (opcao) {
    case 1:
        cadastrar_aluno();
        break;
    case 2:
        listar_alunos();
        break;
    case 3:
        ranking_mergesort();
        break;
    case 4:
        analise_consistencia();
        break;
    case 5:
        par_mais_similar();
        break;
    case 6:
        top_k_alunos();
        break;
    case 7:
        carregar_exemplo();
        break;
    case 0:
        printf("\n  Saindo...\n\n");
        return 0;
    default:
        printf("\n  Opcao invalida!\n");
}
    }

    return 0;
}
