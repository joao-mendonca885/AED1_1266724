#include <stdio.h>
#include <stdlib.h>

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 01/12/2026
Objetivo    : determinar a quantidade de movimentos necessarios para desenhar o labirito de peter.
Dificuldade : Entender essa quantidade de movimentos
Uso de IA   : Ajuda com sintaxe.
-------------------------------------------------------------------------- */ 

int cont = 0; // conta número de idas e voltas

void BFS(int n, int v, int matriz[v][v], int verificados[v]){
    verificados[n] = 1;
    for (int i = 0; i < v; i++){
        if (matriz[n][i] == 1 && !verificados[i]){
            cont++; // marcando quando aprofunda
            BFS(i, v, matriz, verificados);
            cont++; // marcando quando volta
        }
    }
}



int main(){
    int t; // numero de casos de teste
    scanf("%d", &t);
    while (t--){
        int n; // node that start and also finish
        scanf("%d", &n);
        int v, a; // amount of vertices and edges
        scanf("%d %d", &v, &a);
        int matriz[v][v];
        for (int i = 0; i<v; i++){
            for (int j = 0; j<v; j++){
                matriz[i][j] = 0;
            }
        }
        while (a--){
            int v1, v2;
            scanf("%d %d", &v1, &v2);
            matriz[v1][v2] = 1;
            matriz[v2][v1] = 1;  
        }
        int verificados[v];
        for (int i = 0; i<v; i++){
            verificados[i] = 0;
        }
        BFS(n, v, matriz, verificados);
        printf("%d\n", cont);
        cont = 0;
    }

}