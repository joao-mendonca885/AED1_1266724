#include <stdio.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 24/10/2026
Objetivo    : Transformar uma árvore binária de pré-fixo e infixo para pós-fixo.
Dificuldade : Encontrar o padrão de pré-fixo e infixo para gerar o pós-fixo.
Uso de IA   : Ajudou a encontrar esse padrão com dicas.
-------------------------------------------------------------------------- */ 

//pre: (root, left, right)
//in: (left, root, right)
//pos: (left, right, root)

char pre[60], in[60];
int pos; // índice atual no pré-fixo

// imprime o pós-fixo da subárvore cujo infixo é in[ini..fim]
void posfixo(int ini, int fim) {
    if (ini > fim) return;
    char raiz = pre[pos++];
    int k = ini;
    while (in[k] != raiz) k++;   // acha a raiz no infixo
    posfixo(ini, k - 1);         // subárvore esquerda
    posfixo(k + 1, fim);         // subárvore direita
    printf("%c", raiz);
}

int main() {
    int c, n;
    scanf("%d", &c);
    while (c--) { // se c == 0, não há mais casos de teste
        scanf("%d %s %s", &n, pre, in); 
        pos = 0;
        posfixo(0, n - 1);
        printf("\n");
    }
    return 0;
}