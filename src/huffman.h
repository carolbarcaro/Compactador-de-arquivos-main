#ifndef HUFFMAN
#define HUFFMAN

// puxa a fila, porque o Huffman vai usar o tipo No e a fila de prioridade
#include "fila_prioridade.h"

// monta a árvore de Huffman a partir da fila já preenchida
No *monta_arvore_huffman(FilaPrioridade *f);

// imprime a árvore de um jeito visual no terminal
void imprime_arvore_vertical(No *raiz, int nivel);

// libera toda a memória da árvore
void free_arvore_huffman(No *raiz);

#endif