#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "kdtree.h"

int main() {
    ArvoreKD T;
    T.numDims = 2;
    T.raiz = NULL; // inicializa a árvore

    // Pontos 2D
    float p1[] = {3.0, 6.0};
    float p2[] = {17.0, 15.0};
    float p3[] = {13.0, 15.0};
    float p4[] = {6.0, 12.0};
    float p5[] = {9.0, 1.0};
    float p6[] = {2.0, 7.0};
    float p7[] = {10.0, 19.0};

    float *vetores[] = {p1, p2, p3, p4, p5, p6, p7};
    int n = sizeof(vetores) / sizeof(vetores[0]);

    // ----------------------------
    // Construir árvore antiga (inserção sequencial)
    for (int i = 0; i < n; i++) {
        inserirKD(&T, vetores[i]);
    }

    printf("KD-Tree antiga (inserção sequencial):\n");
    imprimirKD(T.raiz, T.numDims, 0);

    // ----------------------------
    // Construir árvore balanceada
    T.raiz = construir(vetores, 0, T.numDims, 0, n - 1);

    printf("\nKD-Tree balanceada:\n");
    imprimirKD(T.raiz, T.numDims, 0);

    // ----------------------------
    // Teste do vizinho mais próximo
    float ponto[] = {9.0, 2.0};
    Resultado melhor;
    melhor.no = NULL;
    melhor.dist = INFINITY;

    melhor = vizinhoMaisProx(T.raiz, 0, T.numDims, ponto, melhor);

    if (melhor.no) {
        printf("\nVizinho mais próximo de (%.1f, %.1f): (", ponto[0], ponto[1]);
        for (int i = 0; i < T.numDims; i++) {
            printf("%.1f", melhor.no->chave[i]);
            if (i < T.numDims - 1) printf(", ");
        }
        printf("), distancia = %.2f\n", melhor.dist);
    } else {
        printf("Nenhum vizinho encontrado.\n");
    }

    return 0;
}
