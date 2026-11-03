#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int conteudo;
    struct no *esq;
    struct no *dir;
}no;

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
        pai ->esq = new;
    }
}

no *montar_encadeamento(int v[], int len){
    no *r = malloc(sizeof(no));
    r->conteudo = v[0];
    r->esq = NULL;
    r->dir = NULL;
    for (int i = 1; i < len; i++){
        inserir (v[i], r);
    }
    return r;
}

void liberar(no *r){
    if (r == NULL) return;
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

void pre(no *r){
    if (r == NULL) return;
    printf(" %d", r->conteudo);
    pre(r->esq);
    pre(r->dir);
}

void in(no *r){
    if (r == NULL) return;
    in(r->esq);
    printf(" %d", r->conteudo);
    in(r->dir);
}

void pos(no *r){
    if (r == NULL) return;
    pos(r->esq);
    pos(r->dir);
    printf(" %d", r->conteudo);
}


int main(){
    int c;
    scanf("%d", &c);
    int n;
    for (int i = 0; i<c; i++){
        scanf("%d", &n);
        int v[n];
        for (int j = 0; j<n; j++){
            scanf(" %d", &v[j]);
        }
        no *r = montar_encadeamento(v, n);
        printf("Case %d:\n", i+1);
        printf("Pre.:");
        pre(r);
        printf("\n");
        printf("In..:");
        in(r);
        printf("\n");
        printf("Post:");
        pos(r);
        printf("\n");
        printf("\n");
        liberar(r);
    }
    return 0;
}