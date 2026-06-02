# Analisador de Desempenho Acadêmico

**Número da Lista**: 15<br>
**Conteúdo da Disciplina**: Dividir e Conquistar<br>

## Alunos

| Matrícula | Aluno                          |
| --------- | ------------------------------ |
| 202017049 | Pedro Lucas Figueiredo Santana |
| 232014487 | Luiz Claudio Barbosa de Farias |

## Vídeo de Apresentação

[Assista no YouTube](https://youtu.be/itHf-2vWhkM)

## Sobre

Ferramenta de linha de comando em C que analisa o desempenho acadêmico de alunos em uma disciplina. O programa oferece um menu interativo onde o usuário pode cadastrar alunos com suas notas e executar quatro tipos de análise, cada uma utilizando um algoritmo clássico de Dividir e Conquistar implementado do zero.

**Contexto do problema:** Um professor quer entender padrões de desempenho na turma — quem está com melhor rendimento, quais alunos oscilam demais nas notas, quais possuem perfis de desempenho similares e como estabelecer a nota de corte para as melhores vagas sem ordenar toda a turma.

---

## Algoritmos Implementados

### 1. Ranking por Média — Mergesort

Ordena os alunos da maior para a menor média usando o algoritmo Mergesort.

**Como funciona:**
1. Divide o array de alunos ao meio recursivamente até ter subarrays de tamanho 1
2. Intercala (merge) os subarrays de volta, comparando as médias e posicionando em ordem decrescente
3. O resultado é o array completamente ordenado

**Complexidade:** O(n log n) em todos os casos (melhor, médio e pior).

**Arquivo:** `src/mergesort.c`

---

### 2. Análise de Consistência — Contagem de Inversões

Mede o quão irregular é o desempenho de cada aluno ao longo do semestre. A ideia é: se esperamos que o aluno melhore com o tempo, cada vez que uma nota anterior é maior que uma posterior, isso é uma **inversão** (uma "queda").

**Como funciona:**
1. Pega a sequência de notas do aluno (ex: [7.5, 8.0, 6.0, 9.0])
2. Usa uma variante do Mergesort que, durante a etapa de merge, conta quantas vezes um elemento da metade direita é menor que um da esquerda — isso indica uma inversão
3. A contagem total de inversões indica o nível de irregularidade

**Classificação:**
- **Consistente** (0-1 inversões): desempenho estável ou crescente
- **Moderado** (2-3 inversões): algumas oscilações
- **Irregular** (4+ inversões): desempenho muito instável

**Complexidade:** O(n log n), contra O(n²) da abordagem por força bruta (dois loops aninhados).

**Arquivo:** `src/inversoes.c`

---

### 3. Par de Alunos mais Similar — Par de Pontos mais Próximos

Encontra os dois alunos cujos perfis de notas são os mais parecidos entre si, usando distância euclidiana.

**Modelagem:** Cada aluno é um ponto num espaço de k dimensões (onde k = número de notas). Por exemplo, um aluno com notas [7.5, 8.0, 8.5, 9.0] é o ponto (7.5, 8.0, 8.5, 9.0) em R⁴.

**Como funciona:**
1. Ordena os pontos (alunos) pela primeira coordenada (primeira nota)
2. Divide o conjunto ao meio
3. Resolve recursivamente para a metade esquerda e direita, encontrando o par mais próximo em cada
4. Pega a menor distância (delta) entre os dois resultados
5. Verifica a **faixa central** — pontos cuja primeira coordenada difere menos que delta do ponto médio — pois o par ótimo pode cruzar a divisão
6. Retorna o melhor entre os três candidatos

**Complexidade:** O(n log n) no caso médio, contra O(n²) da comparação exaustiva de todos os pares.

**Arquivo:** `src/par_proximo.c`

---

### 4. Top K Alunos / Nota de Corte — Mediana das Medianas

Encontra os $K$ melhores alunos e a nota de corte exata sem precisar ordenar toda a base de alunos.

**Como funciona:**
1. O usuário informa o número de vagas ($K$).
2. O algoritmo divide o vetor de alunos em pequenos grupos de 5 elementos.
3. Ordena esses pequenos grupos e encontra a mediana de cada um.
4. Aplica recursão para encontrar a "Mediana das Medianas".
5. Usa essa mediana como pivô para particionar os alunos (Particionamento de Lomuto).
6. Decide em qual lado do vetor está a posição procurada e continua a busca somente naquela metade.

Ao final do processo, a $K$-ésima posição terá a exata "Nota de Corte", e todos os elementos antes dela serão os alunos aprovados.

**Complexidade:** O(n) no pior caso, um diferencial imenso em relação ao $O(n \log n)$ de uma ordenação completa.

**Arquivo:** `src/selecao.c`

---

## Telas e Saídas do Sistema

### Menu Principal
```text
  =========================================
   ANALISADOR DE DESEMPENHO ACADÊMICO
   Dividir e Conquistar - G15 PA 26.1
  =========================================

  [1] Cadastrar aluno
  [2] Listar alunos
  [3] Ranking por média (Mergesort)
  [4] Análise de consistência (Inversões)
  [5] Par de alunos mais similar (Par Próximo)
  [6] Top K Alunos / Nota de Corte (Mediana das Medianas)
  [7] Carregar dados de exemplo
  [0] Sair

  Opção: 
```

### Ranking (Mergesort)
```text
  === RANKING POR MÉDIA (Mergesort) ===

   1. Carla Mendes          Média: 9.00
   2. Ana Silva             Média: 8.25
   3. Isabela Nunes         Média: 8.12
   4. Giovana Lima          Média: 7.75
   5. Elena Souza           Média: 7.62

  Comparações realizadas pelo Mergesort: 23
```

### Análise de Consistência (Inversões)
```text
  === ANÁLISE DE CONSISTÊNCIA (Contagem de Inversões) ===
  (Uma inversão ocorre quando uma nota anterior é maior que uma posterior,
   indicando queda de desempenho ao longo do semestre)

  Aluno                | Inversões | Classificação
  --------------------+-----------+--------------
  Henrique Dias        |     6     | Irregular
  Carla Mendes         |     3     | Moderado
  Ana Silva            |     0     | Consistente
```

### Par mais Similar (Par Próximo)
```text
  === PAR DE ALUNOS MAIS SIMILARES (Par de Pontos mais Próximos) ===

  Aluno 1: Isabela Nunes
    Notas: 7.5, 8.0, 8.0, 9.0

  Aluno 2: Ana Silva
    Notas: 7.5, 8.0, 8.5, 9.0

  Distância euclidiana: 0.5000
  Comparações de distância realizadas: 15
```

### Top K Alunos (Nota de Corte)
```text
  === TOP K ALUNOS (Nota de Corte) ===

  Digite o numero de vagas (K): 3

  -> A nota de corte (mediana das medianas) foi: 8.12 (Aluno: Isabela Nunes)

  === LISTA DE APROVADOS (Top 3) ===

  - Carla Mendes          Media: 9.00
  - Ana Silva             Media: 8.25
  - Isabela Nunes         Media: 8.12
```

---

## Instalação

**Linguagem**: C (C99)<br>
**Compilador**: GCC<br>
**Dependências externas**: Nenhuma (apenas stdlib padrão do C)<br>

```bash
# 1. Clone o repositório
git clone https://github.com/projeto-de-algoritmos-2026/G15__Dividir-e-Conquistar_PA-26.1.git
cd G15__Dividir-e-Conquistar_PA-26.1

# 2. Compile
make

# 3. Execute
./analise
```

### Compilação manual (sem Make)

```bash
gcc -Wall -Wextra -std=c99 -o analise src/main.c src/aluno.c src/mergesort.c src/inversoes.c src/par_proximo.c src/selecao.c -lm
```

### Requisitos

- GCC (qualquer versão com suporte a C99)
- Make (opcional, pode compilar manualmente)
- Linux ou macOS (testado em ambos)

---

## Uso

Ao executar `./analise`, o programa exibe um menu interativo com as seguintes opções:

```
  =========================================
   ANALISADOR DE DESEMPENHO ACADÊMICO
   Dividir e Conquistar - G15 PA 26.1
  =========================================

  [1] Cadastrar aluno
  [2] Listar alunos
  [3] Ranking por média (Mergesort)
  [4] Análise de consistência (Inversões)
  [5] Par de alunos mais similar (Par Próximo)
  [6] Top K Alunos / Nota de Corte (Mediana das Medianas)
  [7] Carregar dados de exemplo
  [0] Sair
```

### Descrição das opções

1. **Cadastrar aluno** — Solicita nome, quantidade de notas (2-10) e cada nota individualmente. Valida todas as entradas.
2. **Listar alunos** — Mostra tabela com todos os alunos, suas notas e médias calculadas.
3. **Ranking por média** — Aplica Mergesort e exibe alunos ordenados da maior para menor média, com contagem de comparações.
4. **Análise de consistência** — Conta inversões para cada aluno e classifica como Consistente/Moderado/Irregular.
5. **Par mais similar** — Encontra os dois alunos com notas mais próximas e exibe a distância euclidiana.
6. **Top K Alunos / Nota de Corte** — Recebe a quantidade de vagas e encontra a nota de corte e os alunos aprovados com a Mediana das Medianas.
7. **Carregar dados de exemplo** — Insere 10 alunos com 4 notas cada (dados realistas) para testar rapidamente.
0. **Sair** — Encerra o programa.

### Exemplo de execução completa

```
  Opção: 7
  Dados de exemplo carregados: 10 alunos com 4 notas cada.

  Opção: 6
  === TOP K ALUNOS (Nota de Corte) ===

  Digite o numero de vagas (K): 3

  -> A nota de corte (mediana das medianas) foi: 8.12 (Aluno: Isabela Nunes)

  === LISTA DE APROVADOS (Top 3) ===

  - Carla Mendes          Media: 9.00
  - Ana Silva             Media: 8.25
  - Isabela Nunes         Media: 8.12

  Algoritmo: Mediana das Medianas (O(n))
```

---

## Estrutura do Projeto

```
G15__Dividir-e-Conquistar_PA-26.1/
├── Makefile                 # Regras de compilação
├── README.md                # Este arquivo
├── .gitignore
├── src/
│   ├── main.c              # Menu interativo e fluxo principal
│   ├── aluno.c             # Funções da struct Aluno (média, impressão, cópia)
│   ├── aluno.h             # Definição da struct e constantes
│   ├── mergesort.c         # Mergesort para ranking por média
│   ├── mergesort.h
│   ├── inversoes.c         # Contagem de inversões via Mergesort modificado
│   ├── inversoes.h
│   ├── par_proximo.c       # Par de pontos mais próximos em R^k
│   ├── par_proximo.h
│   ├── selecao.c           # Algoritmo de Seleção Determinística (Mediana das Medianas)
│   └── selecao.h
└── docs/
    └── assets/             # Screenshots para o README
```

---

## Complexidade dos Algoritmos

| Algoritmo | Melhor caso | Caso médio | Pior caso | Espaço |
|-----------|-------------|------------|-----------|--------|
| Mergesort (ranking) | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Contagem de Inversões | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Par mais Próximo | O(n log n) | O(n log n) | O(n log² n) | O(n) |
| Mediana das Medianas | O(n) | O(n) | O(n) | O(n) |

Onde n = número de alunos (para Mergesort, Par Próximo e Mediana) ou n = número de notas de um aluno (para Inversões).

---

## Referências

- CORMEN, T. H. et al. **Introduction to Algorithms** (CLRS), 3rd ed. Cap. 2 (Mergesort), Cap. 9 (Medians and Order Statistics), Cap. 33.4 (Closest Pair).
- Notas de aula de Projeto de Algoritmos — UnB, 2026/1.

