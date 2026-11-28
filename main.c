/*
 * main.c - Testa a biblioteca cocktail (cocktail.h / cocktail.c) sobre o TAD Vetor (vec.h / vec.c).
 *
 * Compilar:
 *     gcc -O2 -Wall -Wextra -std=c99 -o main main.c cocktail.c vec.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "vec.h"
#include "cocktail.h"

#define REPETICOES_PEQUENAS 10     /* repetições para médias em instâncias pequenas */
#define LIMITE_REPETICOES   5000   /* acima disso, uma única execução por instância */

/* Gera n valores aleatórios em [0, 999999]. Retorna 0 se faltar memória. */
int gerar_aleatorio(Vetor *v, size_t n) {
    for (size_t i = 0; i < n; i++)
        if (!vetor_inserir(v, rand() % 1000000))
            return 0;
    return 1;
}

/* Gera um vetor ordenado ao contrário */
int gerar_decrescente(Vetor *v, size_t n) {
    for (size_t i = 0; i < n; i++)
        if (!vetor_inserir(v, (int)(n - i)))
            return 0;
    return 1;
}

/* Mede cocktail_sort sobre v, em milissegundos (tempo de CPU). */
double medir_ordenacao(Vetor *v) {
    clock_t inicio = clock();
    cocktail_sort(v);
    clock_t fim = clock();
    return (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
}

/*
 * Executa o teste para um tamanho n e uma ordem de geração.
 * Retorna o tempo médio em ms. *ok recebe 1 se todas as execuções ordenaram corretamente.
 */
double testar(size_t n, int decrescente, int *ok) {
    int    reps = (n <= LIMITE_REPETICOES) ? REPETICOES_PEQUENAS : 1;
    double soma = 0.0;
    *ok = 1;

    for (int r = 0; r < reps; r++) {
        Vetor *v = vetor_criar(n);      /* geração fora da medição */
        if (v == NULL) {
            fprintf(stderr, "Erro: memória insuficiente para %zu elementos\n", n);
            exit(EXIT_FAILURE);
        }

        int gerou = decrescente ? gerar_decrescente(v, n)
                                : gerar_aleatorio(v, n);
        if (!gerou) {
            fprintf(stderr, "Erro: falha ao gerar %zu elementos\n", n);
            exit(EXIT_FAILURE);
        }

        soma += medir_ordenacao(v);

        if (!vetor_crescente(v)) *ok = 0;
        vetor_destruir(v);
    }
    return soma / reps;
}

/* Imprime um tempo em ms (se < 1 s) ou em s (caso contrário). */
void imprimir_tempo(double ms) {
    if (ms < 1000.0)
        printf("%12.3f ms", ms);
    else
        printf("%12.3f  s ", ms / 1000.0);
}

int main(void) {
    const size_t tamanhos[] = {50, 500, 5000, 50000, 500000};
    const int    n_tam      = sizeof(tamanhos) / sizeof(tamanhos[0]);
    int          ok_geral   = 1;

    srand(12345);   /* semente fixa para reprodutibilidade */

    printf("Cocktail-sort - tempos medios (CPU, clock() de <time.h>)\n\n");
    printf("%10s | %15s | %15s | %s\n",
           "n", "aleatorio", "decrescente", "razao dec/alea");
    printf("-----------+-----------------+-----------------+---------------\n");

    for (int k = 0; k < n_tam; k++) {
        int    ok_a, ok_d;
        double t_alea = testar(tamanhos[k], 0, &ok_a);
        double t_dec  = testar(tamanhos[k], 1, &ok_d);

        if (!ok_a || !ok_d) ok_geral = 0;

        printf("%10zu | ", tamanhos[k]);
        imprimir_tempo(t_alea);
        printf(" | ");
        imprimir_tempo(t_dec);
        printf(" | %10.2f\n", t_alea > 0.0 ? t_dec / t_alea : 0.0);
        fflush(stdout);
    }

    printf("\nVerificacao de ordenacao: %s\n", ok_geral ? "OK" : "FALHOU");
    return ok_geral ? EXIT_SUCCESS : EXIT_FAILURE;
}