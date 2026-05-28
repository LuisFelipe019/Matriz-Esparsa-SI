#include "matriz_esparsa.h"
#include <string.h>

/* ═══════════════════════════════════════════════════════════
 *  Funções auxiliares de cabeçalhos
 * ═══════════════════════════════════════════════════════════ */

static Cabecalho *buscarOuCriarCabecalho(Cabecalho **lista, int indice) {
    Cabecalho *ant = NULL, *cur = *lista;
    while (cur && cur->indice < indice) {
        ant = cur;
        cur = cur->prox;
    }
    if (cur && cur->indice == indice)
        return cur;

    /* cria novo cabeçalho */
    Cabecalho *novo = (Cabecalho *)malloc(sizeof(Cabecalho));
    if (!novo) return NULL;
    novo->indice  = indice;
    novo->prox    = cur;
    novo->primeiro = NULL;

    if (ant) ant->prox = novo;
    else     *lista    = novo;

    return novo;
}

static Cabecalho *buscarCabecalho(Cabecalho *lista, int indice) {
    while (lista) {
        if (lista->indice == indice) return lista;
        lista = lista->prox;
    }
    return NULL;
}

static void removerCabecalhoSeVazio(Cabecalho **lista, int indice) {
    Cabecalho *ant = NULL, *cur = *lista;
    while (cur && cur->indice != indice) { ant = cur; cur = cur->prox; }
    if (!cur || cur->primeiro) return;   /* não existe ou ainda tem nós */
    if (ant) ant->prox = cur->prox;
    else     *lista    = cur->prox;
    free(cur);
}

/* ═══════════════════════════════════════════════════════════
 *  Criação / destruição
 * ═══════════════════════════════════════════════════════════ */

MatrizEsparsa *criarMatriz(size_t tamDado) {
    MatrizEsparsa *m = (MatrizEsparsa *)malloc(sizeof(MatrizEsparsa));
    if (!m) return NULL;
    m->linhas     = NULL;
    m->colunas    = NULL;
    m->numLinhas  = 0;
    m->numColunas = 0;
    m->tamDado    = tamDado;
    return m;
}

void destruirMatriz(MatrizEsparsa *m) {
    if (!m) return;
    Cabecalho *cabLin = m->linhas;
    while (cabLin) {
        No *no = cabLin->primeiro;
        while (no) {
            No *prox = no->proxLinha;
            free(no->dado);
            free(no);
            no = prox;
        }
        Cabecalho *proxCab = cabLin->prox;
        free(cabLin);
        cabLin = proxCab;
    }
    Cabecalho *cabCol = m->colunas;
    while (cabCol) {
        Cabecalho *proxCab = cabCol->prox;
        free(cabCol);   /* os nós já foram liberados acima */
        cabCol = proxCab;
    }
    free(m);
}

/* ═══════════════════════════════════════════════════════════
 *  Inserção
 * ═══════════════════════════════════════════════════════════ */

int inserirElemento(MatrizEsparsa *m, int linha, int coluna, void *dado) {
    /* Verificar duplicata */
    if (buscarElemento(m, linha, coluna)) return 0; /* já existe */

    Cabecalho *cabLin = buscarOuCriarCabecalho(&m->linhas,  linha);
    Cabecalho *cabCol = buscarOuCriarCabecalho(&m->colunas, coluna);
    if (!cabLin || !cabCol) return -1;

    No *novo = (No *)malloc(sizeof(No));
    if (!novo) return -1;
    novo->linha   = linha;
    novo->coluna  = coluna;
    novo->dado    = malloc(m->tamDado);
    if (!novo->dado) { free(novo); return -1; }
    memcpy(novo->dado, dado, m->tamDado);
    novo->proxLinha  = NULL;
    novo->proxColuna = NULL;

    /* Inserir na lista da linha (ordenado por coluna) */
    No *ant = NULL, *cur = cabLin->primeiro;
    while (cur && cur->coluna < coluna) { ant = cur; cur = cur->proxLinha; }
    novo->proxLinha = cur;
    if (ant) ant->proxLinha  = novo;
    else     cabLin->primeiro = novo;

    /* Inserir na lista da coluna (ordenado por linha) */
    ant = NULL; cur = cabCol->primeiro;
    while (cur && cur->linha < linha) { ant = cur; cur = cur->proxColuna; }
    novo->proxColuna = cur;
    if (ant) ant->proxColuna  = novo;
    else     cabCol->primeiro = novo;

    if (linha   >= m->numLinhas)  m->numLinhas  = linha  + 1;
    if (coluna  >= m->numColunas) m->numColunas = coluna + 1;

    return 1;
}

/* ═══════════════════════════════════════════════════════════
 *  Remoção
 * ═══════════════════════════════════════════════════════════ */

int removerElemento(MatrizEsparsa *m, int linha, int coluna) {
    Cabecalho *cabLin = buscarCabecalho(m->linhas,  linha);
    Cabecalho *cabCol = buscarCabecalho(m->colunas, coluna);
    if (!cabLin || !cabCol) return 0;

    /* Remover da lista da linha */
    No *ant = NULL, *cur = cabLin->primeiro;
    while (cur && cur->coluna != coluna) { ant = cur; cur = cur->proxLinha; }
    if (!cur) return 0;
    if (ant) ant->proxLinha   = cur->proxLinha;
    else     cabLin->primeiro = cur->proxLinha;

    /* Remover da lista da coluna */
    No *antC = NULL, *curC = cabCol->primeiro;
    while (curC && curC->linha != linha) { antC = curC; curC = curC->proxColuna; }
    if (curC) {
        if (antC) antC->proxColuna  = curC->proxColuna;
        else      cabCol->primeiro  = curC->proxColuna;
    }

    free(cur->dado);
    free(cur);

    removerCabecalhoSeVazio(&m->linhas,  linha);
    removerCabecalhoSeVazio(&m->colunas, coluna);

    return 1;
}

/* ═══════════════════════════════════════════════════════════
 *  Busca
 * ═══════════════════════════════════════════════════════════ */

void *buscarElemento(MatrizEsparsa *m, int linha, int coluna) {
    Cabecalho *cabLin = buscarCabecalho(m->linhas, linha);
    if (!cabLin) return NULL;
    No *cur = cabLin->primeiro;
    while (cur) {
        if (cur->coluna == coluna) return cur->dado;
        cur = cur->proxLinha;
    }
    return NULL;
}

No *primeiroDaLinha(MatrizEsparsa *m, int linha) {
    Cabecalho *cabLin = buscarCabecalho(m->linhas, linha);
    if (!cabLin) return NULL;
    return cabLin->primeiro;
}
