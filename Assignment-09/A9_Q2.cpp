// 2. Depth First Search (DFS)

#include <iostream>
using namespace std;

#define MAX_V 50

void DFSUtil(int adj[MAX_V][MAX_V], int V, int u, bool visited[]) {
    visited[u] = true;
    cout << u << " ";

    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0 && !visited[v]) {
            DFSUtil(adj, V, v, visited);
        }
    }
}

void DFS(int adj[MAX_V][MAX_V], int V, int start) {
    bool visited[MAX_V] = {false};
    cout << "DFS Traversal starting from vertex " << start << ": ";
    DFSUtil(adj, V, start, visited);
    cout << endl;
}

int main() {
    int V, E, adj[MAX_V][MAX_V] = {0};
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    int start;
    cout << "Enter starting vertex for DFS: ";
    cin >> start;

    DFS(adj, V, start);
    return 0;
}
