#include <stdio.h>
#include <stdlib.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 07/12/2026
Objetivo    : Contar quantos diamantes "<>" podem ser extraídos de cada linha, ignorando a areia ".", usando uma pilha.
Dificuldade : Não esvaziar a pilha entre um caso de teste e outro. 
Uso de IA   : Correção de erros.
-------------------------------------------------------------------------- */

#define MAX 100000 // folga: cada linha tem até 1000 caracteres

typedef struct{
    char itens[MAX];
    int topo; // quantidade de elementos na pilha
}pilha;

void inicializa(pilha *p){ p->topo = 0; }
int vazia(pilha *p){ return p->topo == 0; }
void empilha(pilha *p, char c){ p->itens[p->topo++] = c; }
void desempilha(pilha *p){ p->topo--; }

pilha p; // global para não ocupar a pilha de chamadas do programa

int main(void){
    int n, c;

    scanf("%d", &n);
    while ((c = getchar()) != '\n' && c != EOF); // descarta o resto da linha do N

    for (int caso = 0; caso < n; caso++){
        inicializa(&p); // pilha vazia a cada caso de teste!
        int diamantes = 0;

        // lê a linha caractere por caractere até o fim dela
        while ((c = getchar()) != '\n' && c != EOF){
            if (c == '<'){
                empilha(&p, '<');           // abriu um possível diamante
            }
            else if (c == '>' && !vazia(&p)){
                desempilha(&p);             // fechou o "<" aberto mais recente
                diamantes++;
            }
            // '.', espaços e '>' sem '<' aberto são ignorados
        }
        printf("%d\n", diamantes);
    }
    return 0;
}
