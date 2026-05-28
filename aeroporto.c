#include "aeroporto.h"
#include <string.h>
#include <stdio.h>

/* ═══════════════════════════════════════════════════════════
 *  Criação / destruição
 * ═══════════════════════════════════════════════════════════ */

Grafo *criarGrafo(void) {
    Grafo *g = (Grafo *)malloc(sizeof(Grafo));
    if (!g) return NULL;

    g->capacidade  = MAX_AEROPORTOS_INICIAL;
    g->quantidade  = 0;
    g->aeroportos  = (Aeroporto *)malloc(g->capacidade * sizeof(Aeroporto));
    if (!g->aeroportos) { free(g); return NULL; }

    g->matriz = criarMatriz(sizeof(Voo));
    if (!g->matriz) { free(g->aeroportos); free(g); return NULL; }

    return g;
}

void destruirGrafo(Grafo *g) {
    if (!g) return;
    destruirMatriz(g->matriz);
    free(g->aeroportos);
    free(g);
}

/* ═══════════════════════════════════════════════════════════
 *  Vetor dinâmico de aeroportos
 * ═══════════════════════════════════════════════════════════ */

static int expandirVetor(Grafo *g) {
    int novaCapacidade = g->capacidade * 2;
    Aeroporto *novo = (Aeroporto *)realloc(g->aeroportos,
                                           novaCapacidade * sizeof(Aeroporto));
    if (!novo) return 0;
    g->aeroportos = novo;
    g->capacidade = novaCapacidade;
    return 1;
}

/* ─── Retorna índice do aeroporto pelo código, ou -1 ─── */
int indiceAeroporto(Grafo *g, const char *codigo) {
    for (int i = 0; i < g->quantidade; i++)
        if (strcmp(g->aeroportos[i].codigo, codigo) == 0)
            return i;
    return -1;
}

/* ═══════════════════════════════════════════════════════════
 *  Operação 1 – Cadastrar aeroporto
 * ═══════════════════════════════════════════════════════════ */

int cadastrarAeroporto(Grafo *g, const char *codigo, const char *cidade) {
    if (indiceAeroporto(g, codigo) >= 0) {
        printf("[FALHA] Aeroporto '%s' ja esta cadastrado.\n", codigo);
        return 0;
    }
    if (g->quantidade == g->capacidade && !expandirVetor(g)) {
        printf("[FALHA] Memoria insuficiente para novo aeroporto.\n");
        return 0;
    }
    Aeroporto *a = &g->aeroportos[g->quantidade];
    strncpy(a->codigo, codigo, MAX_CODIGO - 1);
    a->codigo[MAX_CODIGO - 1] = '\0';
    strncpy(a->cidade, cidade, MAX_CIDADE - 1);
    a->cidade[MAX_CIDADE - 1] = '\0';

    printf("[OK] Aeroporto %s (%s) cadastrado no indice %d.\n",
           codigo, cidade, g->quantidade);
    g->quantidade++;
    return 1;
}

/* ═══════════════════════════════════════════════════════════
 *  Operação 2 – Cadastrar voo
 * ═══════════════════════════════════════════════════════════ */

int cadastrarVoo(Grafo *g, int numeroVoo,
                 const char *codOrigem, const char *codDestino) {
    int orig = indiceAeroporto(g, codOrigem);
    int dest = indiceAeroporto(g, codDestino);

    if (orig < 0) {
        printf("[FALHA] Aeroporto de origem '%s' nao encontrado.\n", codOrigem);
        return 0;
    }
    if (dest < 0) {
        printf("[FALHA] Aeroporto de destino '%s' nao encontrado.\n", codDestino);
        return 0;
    }
    if (orig == dest) {
        printf("[FALHA] Origem e destino nao podem ser o mesmo aeroporto.\n");
        return 0;
    }
    if (numeroVoo <= 0) {
        printf("[FALHA] Numero de voo invalido.\n");
        return 0;
    }

    /* Verifica duplicata de número de voo nessa rota */
    Voo *existente = (Voo *)buscarElemento(g->matriz, orig, dest);
    if (existente && existente->numero == numeroVoo) {
        printf("[FALHA] Voo %d ja existe nessa rota.\n", numeroVoo);
        return 0;
    }

    Voo voo = { numeroVoo };
    int res = inserirElemento(g->matriz, orig, dest, &voo);
    if (res == 1) {
        printf("[OK] Voo %d cadastrado: %s (%s) --> %s (%s).\n",
               numeroVoo,
               g->aeroportos[orig].codigo, g->aeroportos[orig].cidade,
               g->aeroportos[dest].codigo, g->aeroportos[dest].cidade);
        return 1;
    }
    if (res == 0) {
        printf("[FALHA] Ja existe um voo cadastrado nessa rota. "
               "Remova-o antes de inserir outro.\n");
    } else {
        printf("[FALHA] Erro de memoria ao cadastrar voo.\n");
    }
    return 0;
}

/* ═══════════════════════════════════════════════════════════
 *  Operação 3 – Remover voo
 * ═══════════════════════════════════════════════════════════ */

int removerVoo(Grafo *g, int numeroVoo,
               const char *codOrigem, const char *codDestino) {
    int orig = indiceAeroporto(g, codOrigem);
    int dest = indiceAeroporto(g, codDestino);

    if (orig < 0 || dest < 0) {
        printf("[FALHA] Aeroporto(s) nao encontrado(s).\n");
        return 0;
    }

    Voo *voo = (Voo *)buscarElemento(g->matriz, orig, dest);
    if (!voo) {
        printf("[FALHA] Nao existe voo na rota %s -> %s.\n",
               codOrigem, codDestino);
        return 0;
    }
    if (voo->numero != numeroVoo) {
        printf("[FALHA] O voo nessa rota e o %d, nao o %d.\n",
               voo->numero, numeroVoo);
        return 0;
    }

    removerElemento(g->matriz, orig, dest);
    printf("[OK] Voo %d (%s -> %s) removido.\n",
           numeroVoo, codOrigem, codDestino);
    return 1;
}

/* ═══════════════════════════════════════════════════════════
 *  Operação 4 – Listar voos de um aeroporto
 * ═══════════════════════════════════════════════════════════ */

void listarVoos(Grafo *g, const char *codOrigem) {
    int orig = indiceAeroporto(g, codOrigem);
    if (orig < 0) {
        printf("[FALHA] Aeroporto '%s' nao encontrado.\n", codOrigem);
        return;
    }

    No *no = primeiroDaLinha(g->matriz, orig);
    if (!no) {
        printf("[INFO] Nenhum voo partindo de %s (%s).\n",
               codOrigem, g->aeroportos[orig].cidade);
        return;
    }

    printf("\n  Voos partindo de %s (%s):\n",
           codOrigem, g->aeroportos[orig].cidade);
    printf("  %-10s %-8s %s\n", "Voo", "Cod.", "Destino");
    printf("  %-10s %-8s %s\n", "----------", "--------",
           "------------------------------");

    while (no) {
        Voo *voo = (Voo *)no->dado;
        int dest = no->coluna;
        printf("  %-10d %-8s %s\n",
               voo->numero,
               g->aeroportos[dest].codigo,
               g->aeroportos[dest].cidade);
        no = no->proxLinha;
    }
    printf("\n");
}

/* ═══════════════════════════════════════════════════════════
 *  Operação 5 – Listar trajetos (DFS)
 * ═══════════════════════════════════════════════════════════ */

static int visitados[1024];
static int caminho[1024];
static int profundidade;
static int encontrou;

static void dfs(Grafo *g, int atual, int destino) {
    if (atual == destino) {
        encontrou = 1;
        printf("  Trajeto: ");
        for (int i = 0; i < profundidade; i++) {
            printf("%s", g->aeroportos[caminho[i]].codigo);
            if (i < profundidade - 1) printf(" -> ");
        }
        printf("\n");
        return;
    }

    No *no = primeiroDaLinha(g->matriz, atual);
    while (no) {
        int vizinho = no->coluna;
        if (!visitados[vizinho]) {
            visitados[vizinho] = 1;
            caminho[profundidade++] = vizinho;
            dfs(g, vizinho, destino);
            profundidade--;
            visitados[vizinho] = 0;
        }
        no = no->proxLinha;
    }
}

void listarTrajetos(Grafo *g, const char *codOrigem, const char *codDestino) {
    int orig = indiceAeroporto(g, codOrigem);
    int dest = indiceAeroporto(g, codDestino);

    if (orig < 0) {
        printf("[FALHA] Aeroporto de origem '%s' nao encontrado.\n", codOrigem);
        return;
    }
    if (dest < 0) {
        printf("[FALHA] Aeroporto de destino '%s' nao encontrado.\n", codDestino);
        return;
    }
    if (orig == dest) {
        printf("[FALHA] Origem e destino sao o mesmo aeroporto.\n");
        return;
    }

    memset(visitados, 0, sizeof(visitados));
    profundidade = 0;
    encontrou    = 0;

    visitados[orig] = 1;
    caminho[profundidade++] = orig;

    printf("\n  Trajetos possiveis de %s (%s) ate %s (%s):\n",
           codOrigem, g->aeroportos[orig].cidade,
           codDestino, g->aeroportos[dest].cidade);

    dfs(g, orig, dest);

    if (!encontrou)
        printf("  [INFO] Nenhum trajeto encontrado.\n");
    printf("\n");
}

/* ═══════════════════════════════════════════════════════════
 *  Impressão da matriz (debug / visualização)
 * ═══════════════════════════════════════════════════════════ */

void imprimirGrafo(Grafo *g) {
    if (g->quantidade == 0) {
        printf("[INFO] Nenhum aeroporto cadastrado.\n");
        return;
    }

    printf("\n  === Aeroportos cadastrados ===\n");
    for (int i = 0; i < g->quantidade; i++)
        printf("  [%d] %s - %s\n", i,
               g->aeroportos[i].codigo, g->aeroportos[i].cidade);

    printf("\n  === Matriz de adjacencia (voos) ===\n");
    printf("  %8s", "");
    for (int j = 0; j < g->quantidade; j++)
        printf(" %6s", g->aeroportos[j].codigo);
    printf("\n");

    for (int i = 0; i < g->quantidade; i++) {
        printf("  %8s", g->aeroportos[i].codigo);
        for (int j = 0; j < g->quantidade; j++) {
            Voo *v = (Voo *)buscarElemento(g->matriz, i, j);
            if (v)  printf(" %6d", v->numero);
            else    printf(" %6s", "-");
        }
        printf("\n");
    }
    printf("\n");
}
