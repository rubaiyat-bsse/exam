#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// Structure to represent a weighted edge
struct Edge {
    int to;
    int weight;
};

struct Graph {
    int V;
    vector<vector<Edge>> adjList;
};

// Global arrays for tracking MST properties
vector<int> key;
vector<int> parent;
vector<bool> in_Q;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.adjList.assign(V, vector<Edge>());
}

void initGlobalArrays(int V) {
    key.assign(V, INT_MAX);
    parent.assign(V, -1);
    in_Q.assign(V, true);
}

// MST-PRIM(G, w, r)
void MST_Prim(const Graph &G, int r) {
    int V = G.V;
    initGlobalArrays(V);
    
    // Min-priority queue to store pairs of (key, vertex)
    // std::greater is used to create a min-heap
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> Q;

    // Initialize the root node
    key[r] = 0;
    Q.push({0, r});

    while (!Q.empty()) {
        // u = EXTRACT-MIN(Q)
        int u = Q.top().second;
        Q.pop();

        // If the vertex was already extracted (due to lack of decrease-key in std::priority_queue), ignore it
        if (!in_Q[u]) {
            continue;
        }

        // Mark u as extracted from Q
        in_Q[u] = false;

        // for each v in G.Adj[u]
        for (const Edge& edge : G.adjList[u]) {
            int v = edge.to;
            int weight = edge.weight;

            // if v in Q and w(u, v) < v.key
            if (in_Q[v] && weight < key[v]) {
                // v.pi = u
                parent[v] = u;
                // v.key = w(u, v)
                key[v] = weight;
                // DECREASE-KEY (simulated by pushing the new smaller key)
                Q.push({key[v], v});
            }
        }
    }
}

// Separate function for printing the constructed MST
void printMST(int V, int r) {
    cout << "Edges in the Minimum Spanning Tree (Prim's):\n";
    int total_weight = 0;
    for (int i = 0; i < V; i++) {
        if (i != r && parent[i] != -1) {
            cout << parent[i] << " - " << i << " \tWeight: " << key[i] << "\n";
            total_weight += key[i];
        }
    }
    cout << "Total MST Weight: " << total_weight << "\n";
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
        int u, v, w;
        cin >> u >> v >> w;
        // Undirected graph
        G.adjList[u].push_back({v, w});
        G.adjList[v].push_back({u, w});
    }

    // Run Prim's algorithm starting from vertex 0 (or any valid vertex)
    int root = 0;
    MST_Prim(G, root);
    printMST(V, root);

    return 0;
}