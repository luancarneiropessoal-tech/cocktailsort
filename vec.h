#ifndef VEC_H
#define VEC_H

#include <stddef.h>

typedef struct Vetor Vetor;

/* criação e destruição */
Vetor  *vetor_criar(size_t capacidade_inicial);   /* vazio; capacidade mínima 1 */
void    vetor_destruir(Vetor *v);

/* consultas */
size_t  vetor_tamanho(const Vetor *v);            /* elementos em uso */
size_t  vetor_capacidade(const Vetor *v);         /* elementos alocados no total */
int    *vetor_dados(Vetor *v);                    /* acesso direto ao bloco (para algoritmos) */


int     vetor_esta_cheio(const Vetor *v);         /* 1 se tamanho == capacidade */
int     vetor_crescente(const Vetor *v);          /* 1 se está em ordem crescente */

/* capacidade */
int     vetor_redimensionar(Vetor *v, size_t nova_capacidade); /* 0 em erro */
int     vetor_encolher(Vetor *v);                 /* capacidade = max(tamanho, 1) */

/* operações sobre elementos */
int     vetor_push(Vetor *v, int valor);       /* dobra a capacidade se estiver cheio */
int     vetor_pop(Vetor *v, int *valor);
int     vetor_obter(const Vetor *v, size_t i, int *valor);


/* geração de testes */
int     vetor_preencher_aleatorio(Vetor *v, size_t n);   /* valores em [0, 999999] */

#endif