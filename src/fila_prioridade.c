#include <stdio.h>
#include <stdlib.h>
#include <string.h>        // ← adiciona isso
#include "fila_prioridade.h"

// cria uma fila vazia
boolean nova_fila_prioridade(FilaPrioridade *f)
{
    // se o ponteiro da fila for inválido, já falha
    if (!f)
        return false;

    // começo da fila vazio
    f->cabeca = NULL;

    // tamanho começa em zero
    f->tamanho = 0;

    return true;
}

// libera todos os nós da fila
boolean free_fila_prioridade(FilaPrioridade *f)
{
    // se a fila não existir, falha
    if (!f)
        return false;

    // começa pelo primeiro nó
    No *atual = f->cabeca;

    // vai andando nó por nó
    while (atual)
    {
        // guarda o próximo antes de apagar o atual
        No *prox = atual->prox;

        // libera o atual
        free(atual);

        // anda pro próximo
        atual = prox;
    }

    // no fim, fila volta a ficar vazia
    f->cabeca = NULL;
    f->tamanho = 0;

    return true;
}

// verifica se a fila está vazia
boolean fila_vazia(FilaPrioridade f)
{
    return f.cabeca == NULL;
}

// cria um nó novo
No *cria_no_huffman(const char *c, U32 freq)
{
    No *novo = (No *)malloc(sizeof(No));
    if (!novo)
        return NULL;

    // copia a string UTF-8 (até 4 bytes + '\0')
    strncpy(novo->caractere, c, 4);
    novo->caractere[4] = '\0';

    novo->frequencia = freq;
    novo->prox = NULL;
    novo->esq  = NULL;
    novo->dir  = NULL;

    return novo;
}

// insere um nó já pronto na fila
boolean inserir_no_ordenado(FilaPrioridade *f, No *novo)
{
    // checagem básica
    if (!f || !novo)
        return false;

    // aqui a fila fica em ordem crescente
    // ou seja: menor frequência vem primeiro
    if (!f->cabeca || novo->frequencia < f->cabeca->frequencia)
    {
        // encaixa no começo
        novo->prox = f->cabeca;
        f->cabeca = novo;
    }
    else
    {
        // começa a andar pela fila
        No *atual = f->cabeca;

        // anda até achar onde o novo deve entrar
        while (atual->prox && atual->prox->frequencia <= novo->frequencia)
            atual = atual->prox;

        // encaixa o novo no meio ou no fim
        novo->prox = atual->prox;
        atual->prox = novo;
    }

    // aumenta o tamanho da fila
    f->tamanho++;

    return true;
}

// cria um nó e já insere ele ordenado
boolean inserir_ordenado(FilaPrioridade *f, const char *c, U32 freq)
{
    No *novo = cria_no_huffman(c, freq);
    if (!novo)
        return false;
    return inserir_no_ordenado(f, novo);
}

// olha o primeiro da fila sem remover
boolean recupere_da_fila(FilaPrioridade f, char *c, U32 *freq)
{
    if (fila_vazia(f))
        return false;

    strncpy(c, f.cabeca->caractere, 4);  // ← era *c = ..., agora copia a string
    c[4] = '\0';
    *freq = f.cabeca->frequencia;

    return true;
}

// tira o primeiro nó da fila sem apagar ele
No *retira_primeiro_no(FilaPrioridade *f)
{
    // se a fila não existir ou estiver vazia, retorna nulo
    if (!f || fila_vazia(*f))
        return NULL;

    // guarda quem vai sair
    No *removido = f->cabeca;

    // cabeça passa a ser o próximo
    f->cabeca = f->cabeca->prox;

    // corta a ligação com a fila
    removido->prox = NULL;

    // diminui o tamanho
    f->tamanho--;

    // devolve o nó, porque o Huffman ainda vai usar ele
    return removido;
}

// remove o primeiro nó da fila e apaga ele da memória
boolean remova_da_fila(FilaPrioridade *f)
{
    // pega o primeiro nó
    No *removido = retira_primeiro_no(f);

    // se não conseguiu pegar, falha
    if (!removido)
        return false;

    // libera a memória dele
    free(removido);

    return true;
}

// lê o arquivo e conta a frequência de cada caractere
boolean fila_do_arquivo(FilaPrioridade *f, const char *caminho)
{
    if (!f || !caminho)
        return false;

    FILE *arq = fopen(caminho, "rb");
    if (!arq)
    {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s'\n", caminho);
        return false;
    }

    // tabela de frequências indexada por codepoint Unicode (U32)
    // usamos uma lista encadeada simples pra não explodir memória
    // com um array de 1 milhão de posições
    typedef struct EntradaFreq {
        char           seq[5];
        U32            freq;
        struct EntradaFreq *prox;
    } EntradaFreq;

    // tabela hash pequena pra guardar as frequências
    #define TAM_HASH 1024
    EntradaFreq *tabela[TAM_HASH] = {0};

    // função hash simples pra string curta
    #define HASH(s) ((unsigned char)(s)[0] * 31 + (unsigned char)(s)[1]) % TAM_HASH

    // descobre quantos bytes tem a sequência UTF-8 a partir do primeiro byte
    #define UTF8_LEN(b) \
        ((unsigned char)(b) < 0x80 ? 1 : \
         (unsigned char)(b) < 0xE0 ? 2 : \
         (unsigned char)(b) < 0xF0 ? 3 : 4)

    unsigned char buf[4];
    int primeiro;

    while ((primeiro = fgetc(arq)) != EOF)
    {
        unsigned char b0 = (unsigned char)primeiro;

        // ignora espaços e quebras de linha
        if (b0 == ' ' || b0 == '\n' || b0 == '\t' || b0 == '\r')
            continue;

        // descobre o tamanho da sequência
        int len = UTF8_LEN(b0);
        buf[0] = b0;

        // lê os bytes de continuação
        boolean ok = true;
        for (int i = 1; i < len; i++)
        {
            int ch = fgetc(arq);
            if (ch == EOF) { ok = false; break; }
            buf[i] = (unsigned char)ch;
        }
        if (!ok) break;

        // monta a string do caractere
        char seq[5] = {0};
        for (int i = 0; i < len; i++)
            seq[i] = (char)buf[i];

        // procura na tabela hash
        unsigned int h = HASH(seq);
        EntradaFreq *entrada = tabela[h];
        while (entrada)
        {
            if (strncmp(entrada->seq, seq, 5) == 0)
                break;
            entrada = entrada->prox;
        }

        if (entrada)
        {
            // já existe, só soma
            entrada->freq++;
        }
        else
        {
            // cria entrada nova
            EntradaFreq *nova = (EntradaFreq *)malloc(sizeof(EntradaFreq));
            if (!nova) { fclose(arq); return false; }
            strncpy(nova->seq, seq, 5);
            nova->freq = 1;
            nova->prox = tabela[h];
            tabela[h]  = nova;
        }
    }

    fclose(arq);

    // monta a fila a partir da tabela
    nova_fila_prioridade(f);

    for (int i = 0; i < TAM_HASH; i++)
    {
        EntradaFreq *entrada = tabela[i];
        while (entrada)
        {
            EntradaFreq *prox = entrada->prox;
            inserir_ordenado(f, entrada->seq, entrada->freq);
            free(entrada);
            entrada = prox;
        }
    }

    return true;
}
