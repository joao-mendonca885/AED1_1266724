#include <stdio.h>
#include <string.h>   // para o memset

/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : João Victor Cardoso Mendonça
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 05/12/2026
Objetivo    : printar a exploração do dfs.
Dificuldade : Como pular os espaços
Uso de IA   : Ajuda com a implementação do pulo dos espaços
-------------------------------------------------------------------------- */ 

int adj[20][20];   // adj[u][w] = 1 se existe porta u -> w
int visitado[20];  // o "giz": 1 = já entrei nessa sala
int V;             // quantidade de salas
int imprimiu;      // 1 se a exploração atual escreveu alguma linha

void dfs(int u, int prof){
    visitado[u] = 1;                      // REGRA 1: entrei na sala u → giz

    for (int w = 0; w < V; w++){          // REGRA 2: olha as portas em ordem
        if (adj[u][w] == 1){              // existe porta u → w?
            imprimiu = 1;
            printf("%*s", 2 * prof, "");  // recuo: 2*prof espaços

            if (visitado[w] == 0){        // sala SEM giz → anota e ENTRA
                printf("%d-%d pathR(G,%d)\n", u, w, w);
                dfs(w, prof + 1);         // desce um nível
            }
            else {                        // sala COM giz → só anota
                printf("%d-%d\n", u, w);
            }
        }
    }
}                                         // REGRA 3: acabaram as portas → volta

int main(void){
    int N, E, a, b;
    scanf("%d", &N);                            // quantos casos de teste

    for (int caso = 1; caso <= N; caso++){
        scanf("%d %d", &V, &E);

        memset(adj, 0, sizeof(adj));            // apaga o labirinto anterior
        memset(visitado, 0, sizeof(visitado));  // apaga o giz

        for (int i = 0; i < E; i++){
            scanf("%d %d", &a, &b);
            adj[a][b] = 1;                      // SÓ a → b (grafo dirigido)
        }

        printf("Caso %d:\n", caso);

        for (int v = 0; v < V; v++){            // passa por todas as salas
            if (visitado[v] == 0){              // sem giz → nova exploração
                imprimiu = 0;
                dfs(v, 1);                      // começa com prof = 1
                if (imprimiu) printf("\n");     // linha em branco só se escreveu algo
            }
        }
    }
    return 0;
}