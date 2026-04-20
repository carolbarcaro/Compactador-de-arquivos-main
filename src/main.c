#include <stdio.h>
#include <stdlib.h>
#include <string.h>        // ← adiciona isso
#include "fila_prioridade.h"
#include "huffman.h"


// nome do arquivo que será lido
#define ARQUIVO "entrada.txt"



// essa função só imprime a fila bonitinha na tela
static void imprime_fila(FilaPrioridade f)
{
    No *atual = f.cabeca;
    printf("%-15s %-10s\n", "Caractere", "Frequencia");
    printf("%-15s %-10s\n", "---------", "----------");
    while (atual)
    {
        // compara a string inteira agora
        if (strcmp(atual->caractere, "\n") == 0)
            printf("%-15s %-10u\n", "\\n", atual->frequencia);
        else if (strcmp(atual->caractere, " ") == 0)
            printf("%-15s %-10u\n", "ESPC", atual->frequencia);
        else if (strcmp(atual->caractere, "\t") == 0)
            printf("%-15s %-10u\n", "\\t", atual->frequencia);
        else
            printf("%-15s %-10u\n", atual->caractere, atual->frequencia);
        atual = atual->prox;
    }
}

// menu pro usuário escolher o que quer fazer
int main() {
    int opcao;

    do {
        printf("\n==== COMPACTADOR DE ARQUIVOS (HUFFMAN) ====\n");
        printf("1 - Compactar arquivo\n");
        printf("2 - Descompactar arquivo\n");
        printf("3 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        if (opcao == 1) {

            // cria a fila
            FilaPrioridade f;

            // ponteiro pra raiz da árvore
            No *raiz;

            // monta a fila com base no arquivo
            if (!fila_do_arquivo(&f, ARQUIVO))
            {
                fprintf(stderr, "Falha ao montar a fila.\n");
                break;
            }

            // mostra qual arquivo foi lido
            printf("Arquivo lido: %s\n", ARQUIVO);

            // mostra quantos caracteres diferentes apareceram
            printf("Caracteres distintos encontrados: %u\n\n", f.tamanho);

            // imprime a fila antes de montar a árvore
            printf("Fila de prioridade (menor frequencia primeiro):\n");
            imprime_fila(f);

            // agora sim monta a árvore de Huffman
            raiz = monta_arvore_huffman(&f);

            // se algo deu errado, encerra
            if (!raiz)
            {
                fprintf(stderr, "Falha ao montar a arvore de Huffman.\n");
                free_fila_prioridade(&f);
                break;
            }

            // imprime a árvore montada
            printf("\nArvore de Huffman (vertical):\n\n");
            imprime_arvore_vertical(raiz, 0);

            // libera a memória da árvore
            free_arvore_huffman(raiz);
        }

        else if (opcao == 2) {
            printf("\n[Descompactando...]\n");
        }

        else if (opcao == 3) {
            printf("\nSaindo...\n");
        }

        else {
            printf("\nOpcao invalida!\n");
        }

    } while (opcao != 3);

    return 0;
}