#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 01/12/2026
Objetivo    : retornar o pos-order.
Dificuldade : Nenhuma em especial.
Uso de IA   : Ajuda com sintaxe.
-------------------------------------------------------------------------- */ 
char pre[30], in[30];
int pos_idx = 0;

void pos(int ini, int fim){
    if (ini > fim) return; // subarvore vazia
    char raiz = pre[pos_idx++]; 
    int k = ini;
    while (raiz != in[k]) k++; // acha o indice da raiz
    pos(ini, k-1); // subarvore esquerda
    pos(k+1, fim); // subarvore direita
    printf("%c", raiz); // print raiz
}


int main(){
    while (scanf("%s %s", pre, in) == 2){
        pos_idx = 0;
        pos(0, strlen(pre) - 1);
        printf("\n");
    }
    return 0;
}