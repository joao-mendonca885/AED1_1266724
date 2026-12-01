#include <stdio.h>

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 10/11/2026
Objetivo    : Encontrar e listar os componentes conexos de um grafo não direcionado.
Dificuldade : Implementar o BFS
Uso de IA   : Ajuda nas estruturas de dados e na implementação do BFS
-------------------------------------------------------------------------- */ 

// matriz de adjascencia
// Ideia: tentar a partir de um vertice alcan
//car todos os outros, mantendo uma lista
// de visitados para ele nao visitar o mesmo vertice
char conversao_char(int n){
    char v = n + 97;
    return v;
}

int conversao_int(char v){
    int n = v - 97;
    return n;
}





void verificacao(int v, int e, int n){
    char v1, v2;
    int matriz[26][26] = {0};
    int verificados[26] = {0};
    for (int j = 0; j<e; j++){
        scanf(" %c %c", &v1, &v2);
        int n1 = conversao_int(v1);
        int n2 = conversao_int (v2);
        matriz[n1][n2] = 1;
        matriz[n2][n1] = 1;       
    }
    printf("Case #%d:\n",n);
    // parte das conexões 
    int cont = 0;
    for (int k = 0; k < v; k++){ // enquanto todos os vertices nao forem verificados
        if (verificados[k] == 1) continue; // pula tudo
        int fila[26];
        int ini = 0;
        int fim = 0;
        int componentes[26] = {0};
        fila[fim++] = k;
        verificados[k] = 1;
        while (ini < fim){ // tem elementos na fila
            int l = fila[ini++]; // retira o primeiro da fila
            componentes[l] = 1; // marca como participante da conexao atual
            for (int i = 0; i<v; i++){
                if (matriz[l][i] == 1 && verificados[i] != 1){ // se tiver conexão com i e i nao esta em verificados
                    verificados[i] = 1;
                    fila[fim++] = i;
                }
            }
        }
        for (int i = 0; i<v; i++){
            if (componentes[i] == 1){
                printf("%c,", conversao_char(i));
            }
        }
        printf("\n");
        cont++;
    }
    printf("%d connected components\n\n", cont);   
}




int main() {
    
    int n;  // numbero of tests
    scanf("%d", &n);
    
    int v, e; // vertices and edges
    for (int i=0; i<n; i++){
        scanf("%d %d", &v, &e);
        verificacao(v, e, i+1);
    }
    return 0;
}