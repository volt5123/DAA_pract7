#include <stdio.h>

int isValid(int v, int pos, int path[], int V, int graph[V][V]) {
    if (graph[path[pos - 1]][v] == 0)
        return 0;
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return 0;
    return 1;
}

int hamCycleUtil(int V, int graph[V][V], int path[], int pos) {
    if (pos == V) {
        if (graph[path[pos - 1]][path[0]] == 1)
            return 1;
        else
            return 0;
    }
    for (int v = 1; v < V; v++) {
        if (isValid(v, pos, path, V, graph)) {
            path[pos] = v;
            if (hamCycleUtil(V, graph, path, pos + 1) == 1)
                return 1;
            path[pos] = -1;
        }
    }
    return 0;
}

void printSolution(int V, int path[]) {
    for (int i = 0; i < V; i++)
        printf("%c -> ", 'A' + path[i]);
    printf("%c\n", 'A' + path[0]);
}

int main() {
    int V = 5;
    int graph[5][5] = {
        {0, 1, 1, 0, 1},
        {1, 0, 1, 1, 0},
        {1, 1, 0, 1, 1},
        {0, 1, 1, 0, 1},
        {1, 0, 1, 1, 0}
    };
    int path[V];

    printf("Adjacency Matrix:\n    ");
    for (int i = 0; i < V; i++)
        printf("%c ", 'A' + i);
    printf("\n");

    for (int i = 0; i < V; i++) {
        printf("%c | ", 'A' + i);
        for (int j = 0; j < V; j++)
            printf("%d ", graph[i][j]);
        printf("\n");
    }

    for (int i = 0; i < V; i++)
        path[i] = -1;
    path[0] = 0;

    if (hamCycleUtil(V, graph, path, 1) == 0)
        printf("\nNo Hamiltonian Cycle exists.\n");
    else {
        printf("\nHamiltonian Cycle found:\n");
        printSolution(V, path);
    }
    return 0;
}
