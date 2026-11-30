// 4. Dijkstra's Shortest Path Algorithm

#include <iostream>
#include <climits>
using namespace std;

#define MAX_V 50

int minDistance(int dist[], bool visited[], int V) {
    int minVal = INT_MAX, minIdx = -1;
    for (int v = 0; v < V; v++) {
        if (!visited[v] && dist[v] <= minVal) {
            minVal = dist[v];
            minIdx = v;
        }
    }
    return minIdx;
}

void dijkstra(int graph[MAX_V][MAX_V], int V, int src) {
    int dist[MAX_V];
    bool visited[MAX_V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited, V);
        if (u == -1 || dist[u] == INT_MAX) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "Vertex\tShortest Distance from Source (" << src << ")\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t";
        if (dist[i] == INT_MAX) cout << "INF\n";
        else cout << dist[i] << "\n";
    }
}

int main() {
    int V, E, graph[MAX_V][MAX_V] = {0};
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    cout << "Enter directed/undirected edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u][v] = w;
        graph[v][u] = w;
    }

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    dijkstra(graph, V, src);
    return 0;
}
