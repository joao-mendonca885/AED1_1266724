#include <stdio.h>
#include <stdlib.h>
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 18/11/2026
Objetivo    : Vê se há loops
Uso de IA   : Explicação do algoritimo de Kunh e montagem da estrutura da lista de adjacencia
-------------------------------------------------------------------------- */ 

typedef struct node{
    int conteudo;
    struct node *prox;
}node;

typedef struct graph{
    int n; // number of vertices
    node **adj; // adjacency list
}graph;

node *create_node(int value){
    node *newNode = malloc(sizeof(node));
    newNode->conteudo = value;
    newNode->prox = NULL;
    return newNode;
}

graph *create_graph(int n){
    graph *grafo = malloc(sizeof(graph));
    grafo->adj = malloc(n * sizeof(node *));
    for (int i = 0; i<n; i++){
        grafo->adj[i] = NULL;
    }
    grafo->n = n;
    return grafo;
}

// conexao v1 -> v2
void addEdge(graph *grafo, int v1, int v2){
    node *newNode = create_node(v2);
    newNode->prox = grafo->adj[v1]; // novo no aponta para o inicio atual
    grafo->adj[v1] = newNode; // inicio atual passa a ser o novo no
    // estamos colocando ele no inicio da fila 
}

int tem_loop(int n, graph *grafo, int grau[]){
    int fila[n];
    for (int i = 0; i<n; i++){
        fila[i] = 0;
    }
    int ini = 0;
    int fim = 0;
    for (int i = 0; i<n; i++){
        if (grau[i] == 0){ // se o grau do vertice for 0, quer dizer que ele nao tem dependencias
            fila[fim++] = i; // bota no fim da fila
        }
    }
    while (ini < fim){
        int elemento = fila[ini++]; // tira o primeiro da fila
        node *current = grafo->adj[elemento]; // pega a lista de adjacencia do elemento
        while (current != NULL){
            grau[current->conteudo]--; // decrementa o grau do vertice atual, pq tem grau de entrada
            if (grau[current->conteudo] == 0){ // se o grau do vertice atual for 0, quer dizer que ele nao tem dependencias
                fila[fim++] = current->conteudo; 
            }
            current = current->prox; 
        }
    }
    if (fim < n) return 1; // nem todos os elementos foram postos na fila -> tem loops
    else return 0; 
}

void liberaLinhas(node *linha){
    if (linha == NULL) return;
    liberaLinhas(linha->prox);
    free(linha);
}

void libera(graph *grafo){
    for (int i = 0; i<grafo->n; i++){
        liberaLinhas(grafo->adj[i]);
    }
    free(grafo->adj);
    free(grafo);
}


int main(){
    int t; // tests cases
    scanf("%d", &t);
    int n, m; // number of documents |number of the dependencies
    for (int i = 0; i<t; i++){
        scanf("%d %d", &n, &m);
        graph *grafo = create_graph(n);
        int grau[n];    // grau de cada vertice
        for (int i = 0; i<n; i++){
            grau[i] = 0;
        }
        for (int j = 0; j<m; j++){
            int a, b;
            scanf("%d %d", &a, &b);
            addEdge(grafo, a-1, b-1);
            grau[b-1]++; // incrementa o grau do vertice b
        }       
        if (tem_loop(n, grafo, grau)) printf("SIM\n");
        else printf("NAO\n");
        libera(grafo);
    }
    return 0;
}