#include <stddef.h>
#include "cocktail.h"

void troca(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void cocktail_sort(Vetor *v) {
    size_t n = vetor_tamanho(v);
    if (n <= 1) return;

    int    *l     = vetor_dados(v);
    size_t  i_ini = 0;       /* início da parte ainda desordenada */
    size_t  i_fim = n - 1;   /* fim da parte ainda desordenada    */

    while (i_ini < i_fim) {
        /* Passagem da esquerda para a direita: leva o maior até o fim */
        size_t ini_passagem = i_ini;
        size_t fim_passagem = i_fim;
        i_fim = ini_passagem;
        for (size_t i = ini_passagem; i < fim_passagem; i++) {
            if (l[i] > l[i + 1]) {
                troca(&l[i], &l[i + 1]);
                i_fim = i;           /* último ponto de troca */
            }
        }

        /* Passagem da direita para a esquerda: leva o menor até o início */
        size_t fim_nova = i_fim;
        i_ini = fim_nova;
        for (size_t i = fim_nova; i > ini_passagem; ) {
            i--;
            if (l[i] > l[i + 1]) {
                troca(&l[i], &l[i + 1]);
                i_ini = i;           /* primeiro ponto de troca */
            }
        }
    }
}