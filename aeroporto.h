#ifndef AEROPORTO_H
#define AEROPORTO_H

#include "matriz_esparsa.h"

#define MAX_CODIGO   8
#define MAX_CIDADE   64
#define MAX_AEROPORTOS_INICIAL 10

/* ─── Estrutura do aeroporto (vértice) ─── */
typedef struct {
    char codigo[MAX_CODIGO];   /* ex.: "GRU" */
    char cidade[MAX_CIDADE];   /* ex.: "São Paulo" */
} Aeroporto;

/* ─── Dado armazenado na aresta (voo) ─── */
typedef struct {
    int numero;                /* número do voo */
} Voo;

/* ─── Grafo completo ─── */
typedef struct {
    Aeroporto  *aeroportos;   /* vetor dinâmico */
    int         quantidade;   /* aeroportos cadastrados */
    int         capacidade;   /* capacidade atual do vetor */
    MatrizEsparsa *matriz;    /* matriz esparsa de voos */
} Grafo;

/* ─── Protótipos ─── */
Grafo *criarGrafo(void);
void   destruirGrafo(Grafo *g);

int  cadastrarAeroporto(Grafo *g, const char *codigo, const char *cidade);
int  indiceAeroporto(Grafo *g, const char *codigo);

int  cadastrarVoo(Grafo *g, int numeroVoo,
                  const char *codOrigem, const char *codDestino);
int  removerVoo(Grafo *g, int numeroVoo,
                const char *codOrigem, const char *codDestino);

void listarVoos(Grafo *g, const char *codOrigem);
void listarTrajetos(Grafo *g, const char *codOrigem, const char *codDestino);

void imprimirGrafo(Grafo *g);

#endif /* AEROPORTO_H */
