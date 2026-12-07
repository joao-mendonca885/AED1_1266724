#include <stdio.h>
#include <stdlib.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 07/12/2026
Objetivo    : Gerar a matriz quadrada N x N em que cada elemento é 2^(i+j), alocando a matriz dinamicamente.
Dificuldade : Presentation Error: cada número precisa ocupar a largura do maior elemento da matriz (%*d)
Uso de IA   : Correção de erros.
-------------------------------------------------------------------------- */

// aloca uma matriz n x n: um vetor de ponteiros, e cada ponteiro aponta para uma linha
int **aloca_matriz(int n){
    int **m = (int **) malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++){
        m[i] = (int *) malloc(n * sizeof(int));
    }
    return m;
}

// libera primeiro cada linha e depois o vetor de ponteiros
void libera_matriz(int **m, int n){
    for (int i = 0; i < n; i++) free(m[i]);
    free(m);
}

// conta quantos dígitos tem um número positivo
int digitos(int x){
    int d = 1;
    while (x >= 10){
        x /= 10;
        d++;
    }
    return d;
}

int main(void){
    int n;

    while (scanf("%d", &n) == 1 && n != 0){
        int **m = aloca_matriz(n);

        // M[i][j] = 2^(i+j); o deslocamento 1 << k vale 2^k
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                m[i][j] = 1 << (i + j);
            }
        }

        // o maior elemento é o do canto inferior direito: ele define a largura
        int largura = digitos(m[n - 1][n - 1]);

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (j > 0) printf(" ");          // espaço só ENTRE os números
                printf("%*d", largura, m[i][j]); // %*d: alinha à direita com a largura dada
            }
            printf("\n");
        }
        printf("\n"); // linha em branco depois de cada matriz

        libera_matriz(m, n);
    }
    return 0;
}
