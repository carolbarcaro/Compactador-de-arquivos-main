#include <stdio.h>
#include <stdlib.h>
#include "huffman.h"
#include <string.h>        // ← adiciona isso

// essa função monta a árvore de Huffman
No* monta_arvore_huffman(FilaPrioridade *f)
{
    // se a fila não existir ou estiver vazia, não tem como montar nada
    if (!f || fila_vazia(*f))
        return NULL;

    // enquanto tiver mais de um nó na fila
    // significa que ainda precisamos ir juntando os menores
    while (f->tamanho > 1)
    {
        // pega o menor da fila
        No *esq = retira_primeiro_no(f);

        // pega o segundo menor da fila
        No *dir = retira_primeiro_no(f);

        // ponteiro pro novo nó pai
        No *pai;

        // segurança: se por algum motivo não conseguiu pegar os dois nós
        if (!esq || !dir)
            return NULL;

        // cria um novo nó com a soma das frequências
        // esse nó não representa um caractere de verdade, por isso '\0'
        pai = cria_no_huffman("\0", esq->frequencia + dir->frequencia);
        if (!pai)
            return NULL;

        // liga os dois nós menores como filhos desse novo nó
        pai->esq = esq;
        pai->dir = dir;

        // coloca o nó novo de volta na fila
        // pra ele entrar de novo na disputa com os outros
        if (!inserir_no_ordenado(f, pai))
        {
            free(pai);
            return NULL;
        }
    }

    // no fim sobra só um nó
    // ele é a raiz da árvore inteira
    return retira_primeiro_no(f);
}

// essa função imprime a árvore de lado no terminal
void imprime_arvore_vertical(No *raiz, int nivel)
{
    if (!raiz) return;

    for (int i = 0; i < nivel; i++)
        printf("│   ");

    if (!raiz->esq && !raiz->dir)
    {
        if (strcmp(raiz->caractere, "\n") == 0)
            printf("\\n (%u)\n", raiz->frequencia);
        else if (strcmp(raiz->caractere, "\t") == 0)
            printf("\\t (%u)\n", raiz->frequencia);
        else if (strcmp(raiz->caractere, " ") == 0)
            printf("ESPC (%u)\n", raiz->frequencia);
        else
            printf("%s (%u)\n", raiz->caractere, raiz->frequencia);  // ← %s, não %c
    }
    else
    {
        printf("* (%u)\n", raiz->frequencia);
    }

    imprime_arvore_vertical(raiz->esq, nivel + 1);
    imprime_arvore_vertical(raiz->dir, nivel + 1);
}

// essa função apaga a árvore inteira da memória
void free_arvore_huffman(No *raiz)
{
    // se não tem nó, não tem nada pra apagar
    if (!raiz)
        return;

    // apaga primeiro a subárvore da esquerda
    free_arvore_huffman(raiz->esq);

    // depois a da direita
    free_arvore_huffman(raiz->dir);

    // por último apaga o nó atual
    free(raiz);
}