#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define N 11
#define ANTS 20
#define ITER 50

int main() {
    int d[N][N] = {0}, best = INT_MAX;
    int bestPath[N+1], k = 0;
    double p[N][N];

    srand(1);

    // 1. Initialize distance and pheromone
    for (int i=0; i<N; i++) {
        for (int j=i+1; j<N; j++) {
            d[i][j] = d[j][i] = 10 + (17*k++ % 55);
            p[i][j] = p[j][i] = 1.0;
        }
        p[i][i] = 0;
    }

    // 2. Repeat for multiple iterations
    for (int t=0; t<ITER; t++) {
        double add[N][N] = {0};

        for (int a=0; a<ANTS; a++) {
            int path[N+1] = {0};
            int visited[N] = {1};
            int cur=0, length=0;

            // 3. Construct ant tour
            for (int s=1; s<N; s++) {
                double w[N] = {0}, sum=0;

                // Calculate transition weights
                for (int j=1; j<N; j++)
                    if (!visited[j]) {
                        w[j] = p[cur][j] /
                               (d[cur][j]*d[cur][j]);
                        sum += w[j];
                    }

                // Select next customer
                double r = (rand()/(RAND_MAX+1.0))*sum;
                int next=0;

                for (int j=1; j<N; j++)
                    if (!visited[j]) {
                        next=j;
                        if ((r-=w[j]) < 0)
                            break;
                    }

                path[s]=next;
                visited[next]=1;
                length += d[cur][next];
                cur=next;
            }

            // 4. Return to warehouse
            path[N]=0;
            length += d[cur][0];

            // 5. Save shortest route
            if (length < best) {
                best=length;
                for (int i=0; i<=N; i++)
                    bestPath[i]=path[i];
            }

            // 6. Calculate pheromone deposition
            for (int i=0; i<N; i++) {
                int u=path[i], v=path[i+1];
                add[u][v] += 100.0/length;
                add[v][u] += 100.0/length;
            }
        }

        // 7. Evaporation and deposition
        for (int i=0; i<N; i++)
            for (int j=0; j<N; j++)
                p[i][j] = 0.8*p[i][j] + add[i][j];

        // 8. Plot improvement
        printf("%2d | ", t+1);
        for (int b=0; b<best/10; b++)
            printf("#");
        printf(" %d\n", best);
    }

    // 9. Display final result
    printf("Best route: ");
    for (int i=0; i<=N; i++)
        printf("%d%s", bestPath[i],
               i==N ? "\n" : " -> ");

    printf("Minimum distance found: %d\n", best);

    return 0;
}