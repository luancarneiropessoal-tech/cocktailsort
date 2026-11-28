#include <stdint.h>
#include <stdlib.h>
#include "vec.h"

struct Vetor {
    int    *dados;      /* Bloco alocado dinamicamente                */
    size_t  tamanho;    /* Quantidade de elementos em uso             */
    size_t  capacidade; /* Quantidade total de elementos alocados     */
};


// parametros
size_t vetor_tamanho(const Vetor *v) {
    return v->tamanho;
}
size_t vetor_capacidade(const Vetor *v) {
    return v->capacidade;
}
int *vetor_dados(Vetor *v) {
    return v->dados;
}

int vetor_esta_cheio(const Vetor *v) {
    return v->tamanho == v->capacidade;
}

int vetor_crescente(const Vetor *v) {
    for (size_t i = 1; i < v->tamanho; i++)
        if (v->dados[i - 1] > v->dados[i])
            return 0;
    return 1;
}

// malloc free realloc
Vetor *vetor_criar(size_t capacidade_inicial) {
    Vetor *v = malloc(sizeof *v);
    if (v == NULL) return NULL;

    v->capacidade = capacidade_inicial > 0 ? capacidade_inicial : 1;
    v->dados = malloc(v->capacidade * sizeof *v->dados);
    if (v->dados == NULL) {
        free(v);
        return NULL;
    }
    v->tamanho = 0;
    return v;
}
void vetor_destruir(Vetor *v) {
    if (v != NULL) {
        free(v->dados);
        free(v);
    }
}
int vetor_redimensionar(Vetor *v, size_t nova_capacidade) {
    if (nova_capacidade == 0 || nova_capacidade < v->tamanho)
        return 0;

    int *novo = realloc(v->dados, nova_capacidade * sizeof *novo);
    if (novo == NULL)
        return 0;

    v->dados = novo;
    v->capacidade = nova_capacidade;
    return 1;
}



int vetor_encolher(Vetor *v) {
    size_t nova = v->tamanho > 0 ? v->tamanho : 1;
    if (nova == v->capacidade)
        return 1;
    return vetor_redimensionar(v, nova);
}

int vetor_push(Vetor *v, int valor) {
    if (vetor_esta_cheio(v)) {
        if (v->capacidade > SIZE_MAX / 2)
            return 0;
        if (!vetor_redimensionar(v, v->capacidade * 2))
            return 0;
    }
    v->dados[v->tamanho++] = valor;
    return 1;
}
int vetor_pop(Vetor *v, int *valor) {
    if (v->tamanho == 0)
        return 0;
    *valor = v->dados[--v->tamanho];
    return 1;
}

int vetor_obter(const Vetor *v, size_t i, int *valor) {
    if (i >= v->tamanho)
        return 0;
    *valor = v->dados[i];
    return 1;
}

int vetor_preencher_aleatorio(Vetor *v, size_t n) {
    for (size_t i = 0; i < n; i++)
        if (!vetor_inserir(v, rand() % 1000000))
            return 0;
    return 1;
}