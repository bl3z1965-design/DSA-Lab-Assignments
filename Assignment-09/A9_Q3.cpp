// 3. Minimum Spanning Tree (Kruskal and Prim)

#include <iostream>
#include <climits>
using namespace std;

#define MAX_V 50
#define MAX_E 200

struct Edge {
    int u, v, weight;
};

int findParent(int parent[], int i) {
    while (parent[i] != i) {
        i = parent[i];
    }
    return i;
}

void unionSets(int parent[], int x, int y) {
    int xroot = findParent(parent, x);
    int yroot = findParent(parent, y);
    parent[xroot] = yroot;
}

void kruskalMST(Edge edges[], int V, int E) {
    // Bubble sort edges by weight
    for (int i = 0; i < E - 1; i++) {
        for (int j = 0; j < E - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    int parent[MAX_V];
    for (int i = 0; i < V; i++) parent[i] = i;

    cout << "\n--- Kruskal's MST ---\n";
    int mstWeight = 0, edgesCount = 0;
    for (int i = 0; i < E && edgesCount < V - 1; i++) {
        int uRoot = findParent(parent, edges[i].u);
        int vRoot = findParent(parent, edges[i].v);

        if (uRoot != vRoot) {
            cout << edges[i].u << " - " << edges[i].v << " : " << edges[i].weight << endl;
            mstWeight += edges[i].weight;
            unionSets(parent, uRoot, vRoot);
            edgesCount++;
        }
    }
    cout << "Total MST Weight (Kruskal): " << mstWeight << endl;
}

void primMST(int graph[MAX_V][MAX_V], int V) {
    int parent[MAX_V];
    int key[MAX_V];
    bool inMST[MAX_V];

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        inMST[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++) {
        int minKey = INT_MAX, u = -1;
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    cout << "\n--- Prim's MST ---\n";
    int mstWeight = 0;
    for (int i = 1; i < V; i++) {
        cout << parent[i] << " - " << i << " : " << graph[i][parent[i]] << endl;
        mstWeight += graph[i][parent[i]];
    }
    cout << "Total MST Weight (Prim): " << mstWeight << endl;
}

int main() {
    int V, E;
    int graph[MAX_V][MAX_V] = {0};
    Edge edges[MAX_E];

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
        graph[edges[i].u][edges[i].v] = edges[i].weight;
        graph[edges[i].v][edges[i].u] = edges[i].weight;
    }

    kruskalMST(edges, V, E);
    primMST(graph, V);

    return 0;
}
