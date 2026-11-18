#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int conteudo;
    struct no *esq;
    struct no *dir;
}no;

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 25/10/2026
Objetivo    : Montar uma árvore binária de busca e imprimir seus elementos por nível (percurso em largura).
Dificuldade : Implementar o percurso em largura, pois não sabia como fazer isso.
Uso de IA   : Ajuda com dicas e desenvolvimento da ideia
-------------------------------------------------------------------------- */ 

void inserir(int valor, no *r){
    no *new = malloc(sizeof(no));
    new->conteudo = valor;
    new->esq = NULL;
    new->dir = NULL;
    no *pai = NULL;
    no *atual = r;
    while (atual != NULL){
        pai = atual;
        if (valor >= atual->conteudo){
            atual = atual->dir;
        }
        else {
            atual = atual->esq;
        }
    }
    if (valor >= pai->conteudo){
        pai->dir = new;
    }
    else {
        pai->esq = new;
    }
}

void liberarArvore(no *r){
    if (r == NULL) return;
    liberarArvore(r->esq);
    liberarArvore(r->dir);
    free(r);
}

void levelOrder(no *r, int n){
    no **fila = malloc(n * sizeof(no *)); // vetor de ponteiros
    int ini;
    int fim;
    ini = fim = 0;
    fila[ini] = r;
    int primeiro = 1;
    while (ini <= fim){ 
        no *atual = fila[ini];
        if (primeiro) { 
            printf("%d", atual->conteudo); 
            ini++;
            primeiro = 0;
        }
        else {
            printf(" %d", atual->conteudo);
            primeiro = 0;
            ini++;
        }
        if (atual->esq != NULL){
            fila[++fim] = atual->esq;
        }
        if (atual->dir != NULL){
            fila[++fim] = atual->dir;
        }
    }
    free(fila);
}

int montar_encadeamento(int v[], int len, no *r){
    for (int i = 1; i < len; i++){
        inserir (v[i], r); 
    }
}

int main(){
    int c;
    scanf("%d", &c);
    int n;
    for (int i = 0; i<c; i++){
        no *r = malloc(sizeof(no));
        scanf("%d", &n);
        int v[n];
        for (int j = 0; j<n; j++){
            scanf(" %d", &v[j]);
        }
        r->conteudo = v[0];
        r->esq = NULL;
        r->dir = NULL;
        montar_encadeamento(v, n, r);
        printf("Case %d:\n", i+1);
        levelOrder(r, n);
        liberarArvore(r);
        printf("\n\n");
    }
    return 0;
}