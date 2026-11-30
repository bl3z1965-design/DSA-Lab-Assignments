// 1. Breadth First Search (BFS)

#include <iostream>
using namespace std;

#define MAX_V 50

class Queue {
private:
    int arr[MAX_V];
    int front, rear;

public:
    Queue() : front(-1), rear(-1) {}

    bool isEmpty() {
        return front == -1 || front > rear;
    }

    void enqueue(int val) {
        if (rear == MAX_V - 1) return;
        if (front == -1) front = 0;
        arr[++rear] = val;
    }

    int dequeue() {
        if (isEmpty()) return -1;
        int val = arr[front++];
        if (front > rear) front = rear = -1;
        return val;
    }
};

void BFS(int adj[MAX_V][MAX_V], int V, int start) {
    bool visited[MAX_V] = {false};
    Queue q;

    visited[start] = true;
    q.enqueue(start);

    cout << "BFS Traversal starting from vertex " << start << ": ";
    while (!q.isEmpty()) {
        int u = q.dequeue();
        cout << u << " ";

        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                q.enqueue(v);
            }
        }
    }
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
    cout << "Enter starting vertex for BFS: ";
    cin >> start;

    BFS(adj, V, start);
    return 0;
}
