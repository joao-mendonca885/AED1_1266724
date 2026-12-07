#include <stdio.h>
#include <stdlib.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 07/12/2026
Objetivo    : Ler um vetor de 10 inteiros e trocar todo valor nulo ou negativo por 1, usando apenas ponteiros (sem []).
Dificuldade : formatação da saída (X minúsculo, espaço a mais, texto extra como "digite um valor") 
Uso de IA   : Correção de erros.
-------------------------------------------------------------------------- */

#define TAM 10

int main(void){
    int *X = (int *) malloc(TAM * sizeof(int)); // vetor alocado dinamicamente: nada de []
    int *p;                                    // ponteiro que "anda" pelo vetor

    // leitura + substituição: p começa em X e avança uma posição (um int) por vez
    for (p = X; p < X + TAM; p++){
        scanf("%d", p);          // p já é o endereço da posição atual
        if (*p <= 0) *p = 1;     // zero também é "nulo", por isso o <=
    }

    // impressão: *(X + i) é o mesmo que X[i], só que escrito com ponteiro
    for (int i = 0; i < TAM; i++){
        printf("X[%d] = %d\n", i, *(X + i));
    }

    free(X);
    return 0;
}
