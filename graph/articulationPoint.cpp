#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

struct Graph {
    int V;
    vector<vector<int>> adjList;
};

// Global variables to track DFS state
vector<int> color;
vector<int> d;       // Discovery time
vector<int> low;     // Lowest discovery time reachable from the subtree
vector<int> parent;  // DFS tree parent (pi)
vector<bool> is_ap;  // Mark articulation points
int dfs_timer = 0;

void initGraph(Graph &G, int V) {
    G.V = V;
    G.adjList.assign(V, vector<int>());
}

// ARTICULATION-POINT-DFS-VISIT(G, u)
// Extends the standard CLRS DFS algorithm to track 'low' values and find Cut Vertices.
void DFS_Visit_AP(int u, const Graph &G) {
    color[u] = GREY;
    dfs_timer++;
    d[u] = low[u] = dfs_timer;
    
    int children = 0; // To count independent children in DFS tree

    for (int v : G.adjList[u]) {
        if (color[v] == WHITE) {
            parent[v] = u;
            children++;
            
            DFS_Visit_AP(v, G);

            // Check if the subtree rooted at v has a back-edge to one of the ancestors of u
            low[u] = min(low[u], low[v]);

            // Case 1: u is the root of the DFS tree and has two or more children
            if (parent[u] == -1 && children > 1) {
                is_ap[u] = true;
            }
            
            // Case 2: u is not the root of the DFS tree, and no vertex in the subtree 
            // rooted at v has a back-edge to an ancestor of u
            if (parent[u] != -1 && low[v] >= d[u]) {
                is_ap[u] = true;
            }
            
        } else if (v != parent[u]) {
            // A back-edge is found (v is already discovered and is not the direct parent of u)
            // Update the low value of u to the discovery time of v.
            low[u] = min(low[u], d[v]);
        }
    }
    
    color[u] = BLACK;
}

void ArticulationPoints(const Graph &G) {
    // Initialization (like CLRS DFS)
    color.assign(G.V, WHITE);
    d.assign(G.V, 0);
    low.assign(G.V, 0);
    parent.assign(G.V, -1);
    is_ap.assign(G.V, false);
    dfs_timer = 0;

    for (int u = 0; u < G.V; u++) {
        if (color[u] == WHITE) {
            DFS_Visit_AP(u, G);
        }
    }

    // Print all articulation points
    cout << "Articulation Points (Cut Vertices): ";
    bool found = false;
    for (int u = 0; u < G.V; u++) {
        if (is_ap[u]) {
            cout << u << " ";
            found = true;
        }
    }
    if (!found) cout << "None";
    cout << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int V, E;
    if (!(cin >> V >> E)) return 0;
    
    Graph G;
    initGraph(G, V);

    // Articulation points are typically found on undirected graphs
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        G.adjList[u].push_back(v); 
        G.adjList[v].push_back(u); 
    }

    ArticulationPoints(G);

    return 0;
}