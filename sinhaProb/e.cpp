#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef struct {
    int V;
    vector<vector<int>> adjMatrix;
} Graph;

vector<int> color;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.adjMatrix.assign(V, vector<int>(V, 0));
}

bool isBipartiteBFS(Graph &G, int s) {
    // Assign the first color (0) to the source
    color[s] = 0;
    
    queue<int> Q;
    Q.push(s);

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();
        
        for (int v = 0; v < G.V; v++) {
            if (G.adjMatrix[u][v] == 1) {
                // If unvisited, assign the alternate color (1 - color[u])
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    Q.push(v);
                }
                // If visited and has the same color as the current node, it's not bipartite
                else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    
    return true; // No conflicts found in this component
}

bool checkBipartite(Graph &G) {
    color.assign(G.V, -1); // Initialize all vertices as unvisited (-1)
    
    // Check all components in case the graph is disconnected
    for (int i = 0; i < G.V; i++) {
        if (color[i] == -1) {
            if (!isBipartiteBFS(G, i)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    while(1){
        int V, E;
        // if (!(cin >> V >> E)) return 0;
        
        cin>>V;
        if(V==0) return 0;
        cin>>E;

        Graph G;
        initGraph(G, V);
        
        for (int i = 0; i < E; i++) {
            int u, v;
            cin >> u >> v;
            G.adjMatrix[u][v] = 1;
            G.adjMatrix[v][u] = 1; // Assuming undirected graph
        }
        
        if (checkBipartite(G)) {
            cout << "BICOLORABLE.\n";
        } else {
            cout << "NOT BICOLORABLE.\n";
        }
        

    }
    return 0;
}
