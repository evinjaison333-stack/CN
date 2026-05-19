#include <stdio.h>

#define INF 9999

int main() {

    int n, src;

    int cost[20][20];
    int dist[20];
    int vis[20] = {0};
    int parent[20];

    // Input number of nodes
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Input cost adjacency matrix
    printf("\nEnter cost adjacency matrix:\n");

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            scanf("%d", &cost[i][j]);

            // Replace 0 with INF except diagonal
            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    }

    // Input source node
    printf("\nEnter source node: ");
    scanf("%d", &src);

    // Initialize distance and parent arrays
    for (int i = 0; i < n; i++) {

        dist[i] = cost[src][i];
        parent[i] = src;
    }

    dist[src] = 0;
    vis[src] = 1;

    // Dijkstra Algorithm
    for (int count = 1; count < n; count++) {

        int min_dist = INF;
        int u = -1;

        // Find nearest unvisited node
        for (int i = 0; i < n; i++) {

            if (!vis[i] && dist[i] < min_dist) {

                min_dist = dist[i];
                u = i;
            }
        }

        // Stop if no reachable node exists
        if (u == -1)
            break;

        vis[u] = 1;

        // Relax adjacent nodes
        for (int i = 0; i < n; i++) {

            if (!vis[i] &&
                dist[u] + cost[u][i] < dist[i]) {

                dist[i] = dist[u] + cost[u][i];

                parent[i] = u;
            }
        }
    }

    // Print shortest paths
    printf("\nShortest Paths:\n");

    for (int i = 0; i < n; i++) {

        if (i != src && dist[i] != INF) {

            printf("\nNode %d", i);

            printf("\nCost = %d", dist[i]);

            printf("\nPath = %d", i);

            int p = parent[i];

            while (p != src) {

                printf(" <- %d", p);

                p = parent[p];
            }

            printf(" <- %d\n", src);
        }
    }

    return 0;
}