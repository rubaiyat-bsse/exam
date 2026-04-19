#include <iostream>
#include <vector>
#include <climits>

using namespace std;

#define NIL -1

struct Graph {
    int V;
    vector<vector<int>> W; // Weight matrix
};

// Global matrices for distances (D) and predecessors (pi)
vector<vector<int>> D;
vector<vector<int>> pi;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.W.assign(V, vector<int>(V, INT_MAX));
    for (int i = 0; i < V; i++) {
        G.W[i][i] = 0; // Distance to itself is 0
    }
}

// FLOYD-WARSHALL(W)
void FloydWarshall(const Graph &G) {
    int n = G.V;
    
    // D(0) = W
    D = G.W;
    pi.assign(n, vector<int>(n, NIL));

    // Initialize predecessor matrix pi(0)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && G.W[i][j] != INT_MAX) {
                pi[i][j] = i;
            }
        }
    }

    // Dynamic programming loop
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Prevent integer overflow by checking for INT_MAX
                if (D[i][k] != INT_MAX && D[k][j] != INT_MAX) {
                    if (D[i][j] > D[i][k] + D[k][j]) {
                        D[i][j] = D[i][k] + D[k][j];
                        pi[i][j] = pi[k][j]; // Update predecessor
                    }
                }
            }
        }
    }
}

// PRINT-ALL-PAIRS-SHORTEST-PATH(PI, i, j)
void PrintAllPairsShortestPath(int i, int j) {
    if (i == j) {
        cout << i << " ";
    } else if (pi[i][j] == NIL) {
        cout << "No path from " << i << " to " << j << " exists.\n";
    } else {
        PrintAllPairsShortestPath(i, pi[i][j]);
        cout << j << " ";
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

    // Assuming directed edges (u, v) with weight w
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G.W[u][v] = w; 
    }

    FloydWarshall(G);

    cout << "Shortest Distance Matrix (D):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (D[i][j] == INT_MAX) cout << "INF\t";
            else cout << D[i][j] << "\t";
        }
        cout << "\n";
    }

    // Example path query prompt
    int Q;
    if (cin >> Q) {
        cout << "\n--- Answering " << Q << " Path Queries ---\n";
        while(Q--) {
            int u, v;
            cin >> u >> v;
            cout << "Path from " << u << " to " << v << ": ";
            PrintAllPairsShortestPath(u, v);
            cout << "\nDistance: " << (D[u][v] == INT_MAX ? -1 : D[u][v]) << "\n";
        }
    }

    return 0;
}
