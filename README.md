# Analisador de Desempenho Academico

**Numero da Lista**: 15<br>
**Conteudo da Disciplina**: Dividir e Conquistar<br>

## Alunos

| Matricula | Aluno                          |
| --------- | ------------------------------ |
| 202017049 | Pedro Lucas Figueiredo Santana |
| 232014487 | Luiz Claudio Barbosa de Farias |

## Video de Apresentacao

[Assista no YouTube](URL_DO_VIDEO_AQUI)

## Sobre

Ferramenta de linha de comando em C que analisa o desempenho academico de alunos em uma disciplina. O programa oferece um menu interativo onde o usuario pode cadastrar alunos com suas notas e executar tres tipos de analise, cada uma utilizando um algoritmo classico de Dividir e Conquistar implementado do zero.

**Contexto do problema:** Um professor quer entender padroes de desempenho na turma — quem esta com melhor rendimento, quais alunos oscilam demais nas notas, e quais possuem perfis de desempenho similares (o que pode indicar grupos de estudo ou padroes de aprendizado semelhantes).

---

## Algoritmos Implementados

### 1. Ranking por Media — Mergesort

Ordena os alunos da maior para a menor media usando o algoritmo Mergesort.

**Como funciona:**
1. Divide o array de alunos ao meio recursivamente ate ter subarrays de tamanho 1
2. Intercala (merge) os subarrays de volta, comparando as medias e posicionando em ordem decrescente
3. O resultado e o array completamente ordenado

**Complexidade:** O(n log n) em todos os casos (melhor, medio e pior).

**Arquivo:** `src/mergesort.c`

---

### 2. Analise de Consistencia — Contagem de Inversoes

Mede o quao irregular e o desempenho de cada aluno ao longo do semestre. A ideia e: se esperamos que o aluno melhore com o tempo, cada vez que uma nota anterior e maior que uma posterior, isso e uma **inversao** (uma "queda").

**Como funciona:**
1. Pega a sequencia de notas do aluno (ex: [7.5, 8.0, 6.0, 9.0])
2. Usa uma variante do Mergesort que, durante a etapa de merge, conta quantas vezes um elemento da metade direita e menor que um da esquerda — isso indica uma inversao
3. A contagem total de inversoes indica o nivel de irregularidade

**Classificacao:**
- **Consistente** (0-1 inversoes): desempenho estavel ou crescente
- **Moderado** (2-3 inversoes): algumas oscilacoes
- **Irregular** (4+ inversoes): desempenho muito instavel

**Complexidade:** O(n log n), contra O(n²) da abordagem por forca bruta (dois loops aninhados).

**Arquivo:** `src/inversoes.c`

---

### 3. Par de Alunos mais Similar — Par de Pontos mais Proximos

Encontra os dois alunos cujos perfis de notas sao os mais parecidos entre si, usando distancia euclidiana.

**Modelagem:** Cada aluno e um ponto num espaco de k dimensoes (onde k = numero de notas). Por exemplo, um aluno com notas [7.5, 8.0, 8.5, 9.0] e o ponto (7.5, 8.0, 8.5, 9.0) em R⁴.

**Como funciona:**
1. Ordena os pontos (alunos) pela primeira coordenada (primeira nota)
2. Divide o conjunto ao meio
3. Resolve recursivamente para a metade esquerda e direita, encontrando o par mais proximo em cada
4. Pega a menor distancia (delta) entre os dois resultados
5. Verifica a **faixa central** — pontos cuja primeira coordenada difere menos que delta do ponto medio — pois o par otimo pode cruzar a divisao
6. Retorna o melhor entre os tres candidatos

**Complexidade:** O(n log n) no caso medio, contra O(n²) da comparacao exaustiva de todos os pares.

**Arquivo:** `src/par_proximo.c`

---

## Screenshots

### Menu Principal
![Menu Principal](docs/assets/menu.png)

### Listagem de Alunos
![Listagem](docs/assets/listagem.png)

### Ranking (Mergesort)
![Ranking](docs/assets/ranking.png)

### Analise de Consistencia (Inversoes)
![Consistencia](docs/assets/consistencia.png)

### Par mais Similar (Par Proximo)
![Par Proximo](docs/assets/par_proximo.png)

---

## Instalacao

**Linguagem**: C (C99)<br>
**Compilador**: GCC<br>
**Dependencias externas**: Nenhuma (apenas stdlib padrao do C)<br>

```bash
# 1. Clone o repositorio
git clone https://github.com/projeto-de-algoritmos-2026/G15__Dividir-e-Conquistar_PA-26.1.git
cd G15__Dividir-e-Conquistar_PA-26.1

# 2. Compile
make

# 3. Execute
./analise
```

### Compilacao manual (sem Make)

```bash
gcc -Wall -Wextra -std=c99 -o analise src/main.c src/aluno.c src/mergesort.c src/inversoes.c src/par_proximo.c -lm
```

### Requisitos

- GCC (qualquer versao com suporte a C99)
- Make (opcional, pode compilar manualmente)
- Linux ou macOS (testado em ambos)

---

## Uso

Ao executar `./analise`, o programa exibe um menu interativo com as seguintes opcoes:

```
  =========================================
   ANALISADOR DE DESEMPENHO ACADEMICO
   Dividir e Conquistar - G15 PA 26.1
  =========================================

  [1] Cadastrar aluno
  [2] Listar alunos
  [3] Ranking por media (Mergesort)
  [4] Analise de consistencia (Inversoes)
  [5] Par de alunos mais similar (Par Proximo)
  [6] Carregar dados de exemplo
  [0] Sair
```

### Descricao das opcoes

1. **Cadastrar aluno** — Solicita nome, quantidade de notas (2-10) e cada nota individualmente. Valida todas as entradas.
2. **Listar alunos** — Mostra tabela com todos os alunos, suas notas e medias calculadas.
3. **Ranking por media** — Aplica Mergesort e exibe alunos ordenados do maior para menor media, com contagem de comparacoes.
4. **Analise de consistencia** — Conta inversoes para cada aluno e classifica como Consistente/Moderado/Irregular.
5. **Par mais similar** — Encontra os dois alunos com notas mais proximas e exibe a distancia euclidiana.
6. **Carregar dados de exemplo** — Insere 10 alunos com 4 notas cada (dados realistas) para testar rapidamente.
0. **Sair** — Encerra o programa.

### Exemplo de execucao completa

```
  Opcao: 6
  Dados de exemplo carregados: 10 alunos com 4 notas cada.

  Opcao: 3
  === RANKING POR MEDIA (Mergesort) ===

   1. Carla Mendes          Media: 9.00
   2. Ana Silva             Media: 8.25
   3. Isabela Nunes         Media: 8.12
   4. Giovana Lima          Media: 7.75
   5. Elena Souza           Media: 7.62
   6. Henrique Dias         Media: 7.25
   7. Diego Rocha           Media: 6.50
   8. Bruno Costa           Media: 5.75
   9. Joao Pedro            Media: 5.62
  10. Felipe Araujo         Media: 4.88

  Comparacoes realizadas pelo Mergesort: 23

  Opcao: 4
  === ANALISE DE CONSISTENCIA (Contagem de Inversoes) ===

  Aluno                | Inversoes | Classificacao
  --------------------+-----------+--------------
  Henrique Dias        |     6     | Irregular
  Joao Pedro           |     5     | Irregular
  Bruno Costa          |     4     | Irregular
  Elena Souza          |     4     | Irregular
  Carla Mendes         |     3     | Moderado
  Felipe Araujo        |     1     | Consistente
  Ana Silva            |     0     | Consistente
  Diego Rocha          |     0     | Consistente
  Giovana Lima         |     0     | Consistente
  Isabela Nunes        |     0     | Consistente

  Opcao: 5
  === PAR DE ALUNOS MAIS SIMILARES ===

  Aluno 1: Isabela Nunes
    Notas: 7.5, 8.0, 8.0, 9.0

  Aluno 2: Ana Silva
    Notas: 7.5, 8.0, 8.5, 9.0

  Distancia euclidiana: 0.5000
  Comparacoes de distancia realizadas: 15
```

---

## Estrutura do Projeto

```
G15__Dividir-e-Conquistar_PA-26.1/
├── Makefile                 # Regras de compilacao
├── README.md                # Este arquivo
├── .gitignore
├── src/
│   ├── main.c              # Menu interativo e fluxo principal
│   ├── aluno.c             # Funcoes da struct Aluno (media, impressao, copia)
│   ├── aluno.h             # Definicao da struct e constantes
│   ├── mergesort.c         # Mergesort para ranking por media
│   ├── mergesort.h
│   ├── inversoes.c         # Contagem de inversoes via Mergesort modificado
│   ├── inversoes.h
│   ├── par_proximo.c       # Par de pontos mais proximos em R^k
│   └── par_proximo.h
└── docs/
    └── assets/             # Screenshots para o README
```

---

## Complexidade dos Algoritmos

| Algoritmo | Melhor caso | Caso medio | Pior caso | Espaco |
|-----------|-------------|------------|-----------|--------|
| Mergesort (ranking) | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Contagem de Inversoes | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Par mais Proximo | O(n log n) | O(n log n) | O(n log² n) | O(n) |

Onde n = numero de alunos (para Mergesort e Par Proximo) ou n = numero de notas de um aluno (para Inversoes).

---

## Referencias

- CORMEN, T. H. et al. **Introduction to Algorithms** (CLRS), 3rd ed. Cap. 2 (Mergesort), Cap. 33.4 (Closest Pair).
- Notas de aula de Projeto de Algoritmos — UnB, 2026/1.

