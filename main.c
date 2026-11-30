#include <stdio.h>
#define MAX 20
#define INF 999999

int n, cap[MAX][MAX], parent[MAX];

int bfs(int s, int t) {
    int visited[MAX] = {0}, queue[MAX], front = 0, rear = 0;
    queue[rear++] = s; visited[s] = 1; parent[s] = -1;
    while (front < rear) {
        int u = queue[front++];
        for (int v = 0; v < n; v++) {
            if (!visited[v] && cap[u][v] > 0) {
                parent[v] = u; visited[v] = 1;
                queue[rear++] = v;
                if (v == t) return 1;
            }
        }
    }
    return 0;
}

int edmondsKarp(int s, int t) {
    int maxFlow = 0, u, v, iter = 1;
    while (bfs(s, t)) {
        int flow = INF;
        for (v = t; v != s; v = parent[v]) {      /* find bottleneck */
            u = parent[v];
            if (cap[u][v] < flow) flow = cap[u][v];
        }
        for (v = t; v != s; v = parent[v]) {      /* update residual */
            u = parent[v];
            cap[u][v] -= flow;
            cap[v][u] += flow;
        }
        int path[MAX], k = 0;                      /* print path */
        for (v = t; v != -1; v = parent[v]) path[k++] = v;
        printf("Path %d: ", iter++);
        for (int i = k - 1; i >= 0; i--) printf("%d%s", path[i], i ? " -> " : "");
        printf("  | bottleneck = %d\n", flow);
        maxFlow += flow;
    }
    return maxFlow;
}

int main() {
    int s, t;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter capacity matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cap[i][j]);
    printf("Enter source and sink: ");
    scanf("%d %d", &s, &t);
    printf("\nMaximum Flow = %d\n", edmondsKarp(s, t));
    return 0;
}
