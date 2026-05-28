#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "aeroporto.h"

/* ─── Utilidades de leitura ─── */

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void lerString(const char *prompt, char *dest, int tam) {
    printf("%s", prompt);
    if (fgets(dest, tam, stdin)) {
        dest[strcspn(dest, "\n")] = '\0';  /* remove '\n' */
    }
}

static int lerInteiro(const char *prompt) {
    int v;
    char buf[32];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin)) {
        if (sscanf(buf, "%d", &v) == 1) return v;
    }
    return -1;
}

/* ─── Converte string para maiúsculas in-place ─── */
static void maiusculas(char *s) {
    for (; *s; s++) *s = (char)toupper((unsigned char)*s);
}

/* ═══════════════════════════════════════════════════════════
 *  Handlers do menu
 * ═══════════════════════════════════════════════════════════ */

static void op_cadastrarAeroporto(Grafo *g) {
    char codigo[MAX_CODIGO], cidade[MAX_CIDADE];
    lerString("  Codigo IATA (ex: GRU): ", codigo, MAX_CODIGO);
    maiusculas(codigo);
    lerString("  Nome da cidade       : ", cidade, MAX_CIDADE);
    if (strlen(codigo) == 0 || strlen(cidade) == 0) {
        printf("[FALHA] Campos nao podem ser vazios.\n");
        return;
    }
    cadastrarAeroporto(g, codigo, cidade);
}

static void op_cadastrarVoo(Grafo *g) {
    char orig[MAX_CODIGO], dest[MAX_CODIGO];
    int  num;

    lerString("  Codigo origem  : ", orig, MAX_CODIGO); maiusculas(orig);
    lerString("  Codigo destino : ", dest, MAX_CODIGO); maiusculas(dest);
    num = lerInteiro("  Numero do voo  : ");

    cadastrarVoo(g, num, orig, dest);
}

static void op_removerVoo(Grafo *g) {
    char orig[MAX_CODIGO], dest[MAX_CODIGO];
    int  num;

    lerString("  Codigo origem  : ", orig, MAX_CODIGO); maiusculas(orig);
    lerString("  Codigo destino : ", dest, MAX_CODIGO); maiusculas(dest);
    num = lerInteiro("  Numero do voo  : ");

    removerVoo(g, num, orig, dest);
}

static void op_listarVoos(Grafo *g) {
    char codigo[MAX_CODIGO];
    lerString("  Codigo do aeroporto de origem: ", codigo, MAX_CODIGO);
    maiusculas(codigo);
    listarVoos(g, codigo);
}

static void op_listarTrajetos(Grafo *g) {
    char orig[MAX_CODIGO], dest[MAX_CODIGO];
    lerString("  Codigo de origem : ", orig, MAX_CODIGO); maiusculas(orig);
    lerString("  Codigo de destino: ", dest, MAX_CODIGO); maiusculas(dest);
    listarTrajetos(g, orig, dest);
}

/* ─── Pré-carrega os aeroportos e voos do enunciado ─── */
static void preCarregarDados(Grafo *g) {
    printf("\n  [SISTEMA] Carregando aeroportos e voos iniciais...\n");

    /* Aeroportos (mesma ordem da figura do enunciado) */
    cadastrarAeroporto(g, "BSB", "Brasilia");
    cadastrarAeroporto(g, "CNF", "Belo Horizonte");
    cadastrarAeroporto(g, "GIG", "Rio de Janeiro");
    cadastrarAeroporto(g, "GRU", "Guarulhos (Sao Paulo)");
    cadastrarAeroporto(g, "SSA", "Salvador");

    /* Voos conforme a matriz da figura:
       linha 0 (BSB): SSA(4)=107
       linha 1 (CNF): GIG(2)=555, GRU(3)=101, SSA(4)=214
       linha 2 (GIG): CNF(1)=554, GRU(3)=090
       linha 3 (GRU): BSB(0)=050, CNF(1)=102, GIG(2)=089
       linha 4 (SSA): CNF(1)=215                              */
    cadastrarVoo(g, 107, "BSB", "SSA");
    cadastrarVoo(g, 555, "CNF", "GIG");
    cadastrarVoo(g, 101, "CNF", "GRU");
    cadastrarVoo(g, 214, "CNF", "SSA");
    cadastrarVoo(g, 554, "GIG", "CNF");
    cadastrarVoo(g,  90, "GIG", "GRU");
    cadastrarVoo(g,  50, "GRU", "BSB");
    cadastrarVoo(g, 102, "GRU", "CNF");
    cadastrarVoo(g,  89, "GRU", "GIG");
    cadastrarVoo(g, 215, "SSA", "CNF");

    printf("  [SISTEMA] Dados iniciais carregados com sucesso!\n\n");
}

/* ═══════════════════════════════════════════════════════════
 *  Menu principal
 * ═══════════════════════════════════════════════════════════ */

static void imprimirMenu(void) {
    printf("+--------------------------------------------------+\n");
    printf("|        SISTEMA DE MALHA AEREA - ANAC             |\n");
    printf("+--------------------------------------------------+\n");
    printf("| 1. Cadastrar aeroporto                           |\n");
    printf("| 2. Cadastrar voo                                 |\n");
    printf("| 3. Remover voo                                   |\n");
    printf("| 4. Listar voos de um aeroporto                   |\n");
    printf("| 5. Listar trajetos entre dois aeroportos         |\n");
    printf("| 6. Exibir matriz de adjacencia / aeroportos      |\n");
    printf("| 0. Sair                                          |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Opcao: ");
}

int main(void) {
    Grafo *g = criarGrafo();
    if (!g) {
        fprintf(stderr, "Erro fatal: nao foi possivel alocar o grafo.\n");
        return EXIT_FAILURE;
    }

    preCarregarDados(g);

    int opcao;
    char buf[8];

    do {
        imprimirMenu();
        if (!fgets(buf, sizeof(buf), stdin)) break;
        if (sscanf(buf, "%d", &opcao) != 1) { opcao = -1; }

        printf("\n");
        switch (opcao) {
            case 1: op_cadastrarAeroporto(g); break;
            case 2: op_cadastrarVoo(g);       break;
            case 3: op_removerVoo(g);         break;
            case 4: op_listarVoos(g);         break;
            case 5: op_listarTrajetos(g);     break;
            case 6: imprimirGrafo(g);         break;
            case 0: printf("  Encerrando sistema. Ate logo!\n\n"); break;
            default:
                printf("  [AVISO] Opcao invalida. Tente novamente.\n\n");
        }
    } while (opcao != 0);

    destruirGrafo(g);
    return EXIT_SUCCESS;
}
