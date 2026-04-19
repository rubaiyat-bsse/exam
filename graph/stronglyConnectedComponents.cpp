#include <iostream>
#include <vector>
#include <stack>

using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

struct Graph {
    int V;
    vector<vector<int>> adjList;
};

// Global variables for DFS traverses
vector<int> color;
stack<int> finishStack;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.adjList.assign(V, vector<int>());
}

// Pass 1: standard DFS to compute finish times
void DFS_Visit_Pass1(int u, const Graph &G) {
    color[u] = GREY;

    for (int v : G.adjList[u]) {
        if (color[v] == WHITE) {
            DFS_Visit_Pass1(v, G);
        }
    }
    color[u] = BLACK;
    // Push the vertex to the stack once its DFS is finished.
    // This sorts the vertices by decreasing finish time.
    finishStack.push(u); 
}

// Compute transpose graph G^T (reverse all edges)
Graph getTranspose(const Graph &G) {
    Graph GT;
    initGraph(GT, G.V);
    for (int u = 0; u < G.V; u++) {
        for (int v : G.adjList[u]) {
            GT.adjList[v].push_back(u); // Edge mapped reversed v -> u
        }
    }
    return GT;
}

// Pass 2: DFS on G^T to find each strongly connected component
void DFS_Visit_Pass2(int u, const Graph &GT, vector<int> &component) {
    color[u] = GREY;
    component.push_back(u);

    for (int v : GT.adjList[u]) {
        if (color[v] == WHITE) {
            DFS_Visit_Pass2(v, GT, component);
        }
    }
    color[u] = BLACK;
}

// STRONGLY-CONNECTED-COMPONENTS(G)
void StronglyConnectedComponents(const Graph &G) {
    // 1. Call DFS(G) to compute finishing times u.f for each vertex u.
    color.assign(G.V, WHITE);
    while (!finishStack.empty()) finishStack.pop();

    for (int u = 0; u < G.V; u++) {
        if (color[u] == WHITE) {
            DFS_Visit_Pass1(u, G);
        }
    }

    // 2. Compute G^T
    Graph GT = getTranspose(G);

    // 3. Call DFS(G^T), but in the main loop of DFS, consider the vertices
    //    in order of decreasing u.f (as computed in line 1)
    color.assign(G.V, WHITE);
    
    cout << "Strongly Connected Components are:\n";
    // Using the stack inherently considers the vertices in decreasing finish order.
    while (!finishStack.empty()) {
        int u = finishStack.top();
        finishStack.pop();

        if (color[u] == WHITE) {
            vector<int> component;
            DFS_Visit_Pass2(u, GT, component);
            
            // 4. Output the vertices of each tree in the depth-first forest formed in line 3 
            //    as a separate strongly connected component.
            for (int v : component) {
                cout << v << " ";
            }
            cout << "\n";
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

    StronglyConnectedComponents(G);

    return 0;
}