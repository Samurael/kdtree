Esta biblioteca implementa uma árvore KD (k-dimensional) em C, permitindo armazenar e buscar pontos em um espaço de k dimensões de forma eficiente.

Estruturas Principais

No: representa um nó da árvore, contendo um vetor de coordenadas (chave) e ponteiros para pai e filhos.

ArvoreKD: representa a árvore KD, armazenando a raiz e o número de dimensões.

Resultado: armazena o nó mais próximo encontrado e sua distância euclidiana.

Funcionalidades

criarNo(): cria um novo nó com as coordenadas fornecidas.

inserirKD(): insere um novo nó na árvore KD.

construir(): constrói uma árvore balanceada a partir de um conjunto de vetores.

buscar(): busca por um nó com coordenadas específicas.

vizinhoMaisProx(): encontra o vizinho mais próximo de um ponto dado.

imprimirKD(): imprime a árvore em pré-ordem.

Funções auxiliares: distancia(), iguais(), comparar().
