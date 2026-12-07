#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 05/12/2026
Objetivo    : Implementar uma árvore binária de busca e realizar operações de inserção, remoção e busca.
Dificuldade : função do remover
Uso de IA   : Checagem das funções e orientação para a remoção 
-------------------------------------------------------------------------- */ 

typedef struct node{
    int content;
    struct node *left;
    struct node *right;
}node;

node *createNode(int value){
    node *new = (node *) malloc(sizeof(node));
    new->content = value;
    new->left = NULL;
    new->right = NULL;
    return new;
}

int first;   // 1 = no number printed yet on this line

void printValue(int v){
    if (first){ printf("%d", v); first = 0; }   // first number: no space before it
    else        printf(" %d", v);               // the rest: space BEFORE the number
}

void prefix(node *root){
    if (root == NULL) return;
    printValue(root->content);
    prefix(root->left);
    prefix(root->right);
}

void infix(node *root){
    if (root == NULL) return;
    infix(root->left);
    printValue(root->content);
    infix(root->right);
}

void posfix(node *root){
    if (root == NULL) return;
    posfix(root->left);
    posfix(root->right);
    printValue(root->content);
}

node *insert(node *root, int value){
    if (root == NULL) {
        return createNode(value);
    }
    if (root->content > value){
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }
    return root;
}

int search_element(node *root, int value){
    if (root == NULL) return 0;
    if (root->content == value) return 1;
    if (root->content > value) return search_element(root->left, value);
    else return search_element(root->right, value);
}


node *remove_root(node *root){
    node *p = root;
    node *s = root->left;
    if (s == NULL){ // No left child
        s = root->right; // right side becomes the new root
        free(root);
        return s;
    }
    if (root->right == NULL){ // No right child
        free(root);
        return s; // left side becomes the new root
    }
    // From here on: Two children -> use the predecessor
    while (s->right != NULL){
        p = s;
        s = s->right;
    }
    if (p != root){
        p->right = s->left;
        s->left = root->left; 
    }
    s->right = root->right;
    free(root);
    return s;
}

// same logical idea from the inserting function
node *delete_element(node *root, int value){
    if (root == NULL) return NULL; // (0) Base case: nothing to delete
    
    if (root->content == value){
        return remove_root(root); // return the new root
    }
    
    if (root->content > value) root->left = delete_element(root->left, value);
    else root->right = delete_element(root->right, value);
    
    return root;
}




int main(void){
    node *root = NULL;
    char cmd[10];      // "POSFIXA" has 7 chars + '\0'
    int value;

    while (scanf("%s", cmd) != EOF){            // stops at the end of the input
        if (strcmp(cmd, "I") == 0){
            scanf("%d", &value);
            root = insert(root, value);
        }
        else if (strcmp(cmd, "R") == 0){
            scanf("%d", &value);
            root = delete_element(root, value);
        }
        else if (strcmp(cmd, "P") == 0){
            scanf("%d", &value);
            if (search_element(root, value)) printf("%d existe\n", value);
            else printf("%d nao existe\n", value);
        }
        else if (strcmp(cmd, "INFIXA") == 0){ first = 1; infix(root);  printf("\n"); }
        else if (strcmp(cmd, "PREFIXA") == 0){ first = 1; prefix(root); printf("\n"); }
        else if (strcmp(cmd, "POSFIXA") == 0){ first = 1; posfix(root); printf("\n"); }
    }
    return 0;
}


