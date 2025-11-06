#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "kdtree.h"

int coord_atual;

// Função para criar um novo nó
No* criarNo(float *vetchave) {
    No *novo = (No*) malloc(sizeof(No));
    if (!novo) {
        perror("Erro ao alocar nó");
        exit(1);
    }
    novo->chave = vetchave;
    novo->fe = NULL;
    novo->fd = NULL;
    novo->pai = NULL;
    return novo;
}

// Função para inserir um nó na KD-Tree
void inserirKD(ArvoreKD *T, float *vetchave) {
    int coord = 0;
    No *novo = criarNo(vetchave);

    No *atual = T->raiz;
    No *pai = NULL;

    // Percorre a árvore até encontrar a posição
    while (atual != NULL) {
        pai = atual;
        if (novo->chave[coord] < atual->chave[coord])
            atual = atual->fe;
        else
            atual = atual->fd;

        coord = (coord + 1) % T->numDims;
    }

    novo->pai = pai;

    // Se a árvore estava vazia
    if (pai == NULL) {
        T->raiz = novo;
    } else {
        // Descobre em qual lado inserir
        // (compara na dimensão do pai novamente)
        coord = (coord - 1 + T->numDims) % T->numDims;
        if (novo->chave[coord] < pai->chave[coord])
            pai->fe = novo;
        else
            pai->fd = novo;
    }
}


// Função para comparar se dois vetores (chaves) são iguais
int iguais(float *a, float *b, int k) {
    for (int i = 0; i < k; i++) {
        if (a[i] != b[i])
            return 0;
    }
    return 1;
}

// Função recursiva de busca em KD-Tree
No* buscar(No *r, float *vetchave, int coord, int k) {
    // Caso base: nó NULL ou chave encontrada
    if (r == NULL || iguais(r->chave, vetchave, k))
        return r;

    if (vetchave[coord] < r->chave[coord])
        return buscar(r->fe, vetchave, (coord + 1) % k, k);
    else
        return buscar(r->fd, vetchave, (coord + 1) % k, k);
}

int comparar(const void *a, const void *b) {
    float *p1 = *(float **)a;
    float *p2 = *(float **)b;
    if (p1[coord_atual] < p2[coord_atual]) return -1;
    if (p1[coord_atual] > p2[coord_atual]) return 1;
    return 0;
}

// Função recursiva para construir KD-Tree balanceada
No* construir(float **vetores, int coord, int k, int l, int r) {
    if (l > r)
        return NULL;

    int meio = (l + r) / 2;

    // Define qual coordenada será usada na comparação e ordena
    coord_atual = coord;
    qsort(&vetores[l], r - l + 1, sizeof(float*), comparar);

    // Cria o novo nó
    No *novo = (No*) malloc(sizeof(No));
    novo->chave = vetores[meio];
    novo->fe = NULL;
    novo->fd = NULL;
    novo->pai = NULL;

    // Constrói recursivamente as subárvores esquerda e direita
    if (l <= meio - 1)
        novo->fe = construir(vetores, (coord + 1) % k, k, l, meio - 1);
    if (meio + 1 <= r)
        novo->fd = construir(vetores, (coord + 1) % k, k, meio + 1, r);

    // Define ponteiros de pai (opcional)
    if (novo->fe) novo->fe->pai = novo;
    if (novo->fd) novo->fd->pai = novo;

    return novo;
}


// Função para imprimir a árvore (pré-ordem)
void imprimirKD(No *r, int k, int nivel) {
    if (r == NULL) return;
    for (int i = 0; i < nivel; i++) printf("  ");
    printf("(");
    for (int i = 0; i < k; i++) {
        printf("%.1f", r->chave[i]);
        if (i < k - 1) printf(", ");
    }
    printf(")\n");

    imprimirKD(r->fe, k, nivel + 1);
    imprimirKD(r->fd, k, nivel + 1);
}

// Função para calcular distância euclidiana entre dois pontos (k dimensões)
float distancia(float *a, float *b, int k) {
    float soma = 0;
    for (int i = 0; i < k; i++) {
        float d = a[i] - b[i];
        soma += d * d;
    }
    return sqrtf(soma);
}

// Função recursiva de busca do vizinho mais próximo
Resultado vizinhoMaisProx(No *r, int coord, int k, float *ponto, Resultado melhor) {
    if (r == NULL)
        return melhor;

    // Calcula distância do nó atual ao ponto
    float dist = distancia(r->chave, ponto, k);

    // Atualiza melhor se este nó for mais próximo
    if (dist < melhor.dist) {
        melhor.no = r;
        melhor.dist = dist;
    }

    // Decide qual subárvore explorar primeiro
    No *prim, *sec;
    if (ponto[coord] < r->chave[coord]) {
        prim = r->fe;
        sec = r->fd;
    } else {
        prim = r->fd;
        sec = r->fe;
    }

    // Busca na subárvore primária
    melhor = vizinhoMaisProx(prim, (coord + 1) % k, k, ponto, melhor);

    // Verifica se vale a pena explorar a subárvore secundária
    float diff = fabsf(r->chave[coord] - ponto[coord]);
    if (diff < melhor.dist) {
        Resultado novo = vizinhoMaisProx(sec, (coord + 1) % k, k, ponto, melhor);
        if (novo.dist < melhor.dist)
            melhor = novo;
    }

    return melhor;
}

