// DAG -> no back edges.
#include <iostream>
#include <vector>
#include <list>

using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

struct Graph {
    int V;
    vector<vector<int>> adjList;
};

vector<int> color;
list<int> topo_order;
bool is_DAG = true;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.adjList.assign(V, vector<int>());
}

void DFS_Visit(int u, Graph &G) {
    color[u] = GREY;

    for (int v : G.adjList[u]) {
        if (color[v] == WHITE) {
            DFS_Visit(v, G);
        } else if (color[v] == GREY) {
            // A back edge is detected (pointing to an ancestor in the DFS tree), so it's not a DAG
            is_DAG = false;
        }
    }
    
    color[u] = BLACK;
    // As each vertex finishes, insert it onto the front of a linked list
    topo_order.push_front(u); 
}

void TopologicalSort(Graph &G) {
    color.assign(G.V, WHITE);
    topo_order.clear();
    is_DAG = true;
    
    for (int u = 0; u < G.V; u++) {
        if (color[u] == WHITE) {
            DFS_Visit(u, G);
        }
    }
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int V, E;
    if (!(cin >> V >> E)) return 0;
    
    Graph G;
    initGraph(G, V);

    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        G.adjList[u].push_back(v); 
    }

    TopologicalSort(G);

    if (!is_DAG) {
        cout << "Graph contains a cycle (not a DAG). Topological sort is not possible.\n";
    } else {
        cout << "Topological Sort: ";
        for (int v : topo_order) {
            cout << v << " ";
        }
        cout << "\n";
    }

    return 0;
}