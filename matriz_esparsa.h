#ifndef MATRIZ_ESPARSA_H
#define MATRIZ_ESPARSA_H

#include <stdio.h>
#include <stdlib.h>

/* ─── Nó da lista encadeada (célula da matriz esparsa) ─── */
typedef struct No {
    int linha;
    int coluna;
    void *dado;          /* dado genérico */
    struct No *proxLinha;
    struct No *proxColuna;
} No;

/* ─── Cabeçalho de linha / coluna ─── */
typedef struct Cabecalho {
    int indice;
    struct Cabecalho *prox;
    No *primeiro;
} Cabecalho;

/* ─── Matriz esparsa ─── */
typedef struct {
    Cabecalho *linhas;
    Cabecalho *colunas;
    int numLinhas;
    int numColunas;
    size_t tamDado;      /* tamanho do dado armazenado */
} MatrizEsparsa;

/* ─── Protótipos ─── */
MatrizEsparsa *criarMatriz(size_t tamDado);
void destruirMatriz(MatrizEsparsa *m);

int inserirElemento(MatrizEsparsa *m, int linha, int coluna, void *dado);
int removerElemento(MatrizEsparsa *m, int linha, int coluna);
void *buscarElemento(MatrizEsparsa *m, int linha, int coluna);

/* Itera sobre todos os elementos de uma linha; retorna NULL ao fim */
No *primeiroDaLinha(MatrizEsparsa *m, int linha);

#endif /* MATRIZ_ESPARSA_H */
