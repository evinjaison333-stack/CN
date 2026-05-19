#include <stdio.h>

#define INF 9999

int main() {

    int n;

    int dist[20][20];
    int next[20][20];

    int updated;

    // Input number of routers
    printf("Enter number of routers: ");
    scanf("%d", &n);

    // Input cost matrix
    printf("\nEnter cost adjacency matrix:\n");

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            scanf("%d", &dist[i][j]);

            // Replace 0 with INF except diagonal
            if (dist[i][j] == 0 && i != j)
                dist[i][j] = INF;

            // Initialize next-hop router
            if (dist[i][j] != INF && i != j)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }

    // Distance Vector Routing Updates
    // Similar to Bellman-Ford / Floyd-Warshall

    do {

        updated = 0;

        // Source router
        for (int i = 0; i < n; i++) {

            // Destination router
            for (int j = 0; j < n; j++) {

                // Intermediate router
                for (int k = 0; k < n; k++) {

                    // Relaxation condition
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {

                        dist[i][j] = dist[i][k] + dist[k][j];

                        next[i][j] = next[i][k];

                        updated = 1;
                    }
                }
            }
        }

    } while (updated);

    // Print Routing Tables
    printf("\nRouting Tables:\n");

    for (int i = 0; i < n; i++) {

        printf("\nRouting Table for Router %d:\n", i);

        for (int j = 0; j < n; j++) {

            if (i != j && dist[i][j] != INF) {

                printf("To %d via %d , Distance = %d\n",
                       j,
                       next[i][j],
                       dist[i][j]);
            }
        }
    }

    return 0;
}