#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Consider that will not be repeated elements in the tree.
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 25/10/2026
Objetivo    : Implementar uma árvore binária de busca de letras com inserção, pesquisa e percursos infixo, prefixo e pós-fixo.
Dificuldade : Nenhuma especial.
Uso de IA   : Erros de sintaxe e de comilação
-------------------------------------------------------------------------- */ 
int primeiro;

typedef struct no{
    char letra;
    struct no *esq;
    struct no *dir;
}no;

void pre(no *r){
    if (r == NULL) return;
    if (primeiro) {
        printf("%c", r->letra);
        primeiro = 0;
    }
    else printf(" %c", r->letra);
    pre(r->esq);
    pre(r->dir);
}

void in(no *r){
    if (r == NULL) return;
    in(r->esq);
    if (primeiro) {
        printf("%c", r->letra);
        primeiro = 0;
    }
    else printf(" %c", r->letra);
    in(r->dir);
}

void pos(no *r){
    if (r == NULL) return;
    pos(r->esq);
    pos(r->dir);
    if (primeiro) {
        printf("%c", r->letra);
        primeiro = 0;
    }
    else printf(" %c", r->letra);
}

void verificar_letra(no *r, char letra){
    if (r == NULL) printf("%c nao existe", letra);
    else if (r->letra == letra) printf("%c existe", letra);
    else if (r->letra < letra) verificar_letra(r->dir, letra);
    else verificar_letra(r->esq, letra);
}

no *inserir(no *r, char letra){
    no *novo = malloc(sizeof(no));
    novo->letra = letra;
    novo->dir = NULL;
    novo->esq = NULL;
    if (r == NULL) return novo;
    no *atual = r;
    no *pai = NULL;
    while (atual != NULL){
        pai = atual;
        if (atual->letra > letra){
            atual = atual->esq;
        }
        else {
            atual = atual->dir;
        }
    }
    if (pai->letra > letra){
        pai->esq = novo;
    }
    else {
        pai->dir = novo;
    }
    return r;
}

int main(){
    char s[8];
    no *r = NULL;
    while (scanf("%7[^\n]", s) == 1){
        primeiro = 1;
        getchar(); // consome o \n
        if (strcmp(s, "INFIXA") == 0){ 
            in(r);
            printf("\n");
        }
        else if (strcmp(s, "PREFIXA") == 0){ 
            pre(r);
            printf("\n");
        }
        else if (strcmp(s, "POSFIXA") == 0){
            pos(r);
            printf("\n");
        }
        else if (strlen(s) == 3 && s[0] == 'I') {
            r = inserir(r, s[2]);
        }
        else {
            verificar_letra(r, s[2]);
            printf("\n");
        }
    }
    return 0;
}