#include <math.h>
#include <stdio.h>
#include <stdlib.h>


typedef struct No {
    float *chave;      // vetor de coordenadas (chave[k])
    struct No *fe;     // filho esquerdo
    struct No *fd;     // filho direito
    struct No *pai;    // ponteiro para o pai
} No;

typedef struct {
    No *raiz;
    int numDims;       // número de dimensões (k)
} ArvoreKD;

// Estrutura para armazenar o melhor resultado encontrado
typedef struct {
    No *no;      // ponteiro para o nó mais próximo
    float dist;  // distância euclidiana ao ponto
} Resultado;


No* criarNo(float *vetchave); // Cria um nodo
void inserirKD(ArvoreKD *T, float *vetchave); //Insere um nodo na arvore kd
int iguais(float *a, float *b, int k); // Função para comparar se dois vetores (chaves) são iguais
void imprimirKD(No *r, int k, int nivel); // Função para imprimir a árvore (pré-ordem)
No* construir(float **vetores, int coord, int k, int l, int r); // Função recursiva para construir KD-Tree balanceada

int comparar(const void *a, const void *b);
No* buscar(No *r, float *vetchave, int coord, int k); // Função recursiva de busca em KD-Tree

float distancia(float *a, float *b, int k); // Função para calcular distância euclidiana entre dois pontos (k dimensões)
Resultado vizinhoMaisProx(No *r, int coord, int k, float *ponto, Resultado melhor); // Função recursiva de busca do vizinho mais próximo

