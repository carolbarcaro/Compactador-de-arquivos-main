#ifndef FILA_PRIORIDADE
#define FILA_PRIORIDADE
#include "meustipos.h"

typedef struct No {
    char       caractere[5]; // até 4 bytes UTF-8 + '\0'
    U32        frequencia;
    struct No *prox;
    struct No *esq;
    struct No *dir;
} No;

typedef struct {
    No  *cabeca;
    U32  tamanho;
} FilaPrioridade;

boolean nova_fila_prioridade  (FilaPrioridade *f);
boolean inserir_ordenado      (FilaPrioridade *f, const char *c, U32 freq);
boolean inserir_no_ordenado   (FilaPrioridade *f, No *novo);
boolean recupere_da_fila      (FilaPrioridade f, char *c, U32 *freq);
boolean remova_da_fila        (FilaPrioridade *f);
boolean fila_vazia            (FilaPrioridade f);
boolean free_fila_prioridade  (FilaPrioridade *f);
boolean fila_do_arquivo       (FilaPrioridade *f, const char *caminho);
No*     cria_no_huffman       (const char *c, U32 freq);
No*     retira_primeiro_no    (FilaPrioridade *f);

#endif