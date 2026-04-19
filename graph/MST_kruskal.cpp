#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent a weighted edge
struct Edge {
    int u;
    int v;
    int weight;
};

// For Kruskal's, keeping an edge list is much more convenient than an adjacency list
struct Graph {
    int V;
    int E;
    vector<Edge> edges;
};

// Global arrays for Disjoint-Set (Union-Find) and the resulting MST
vector<int> parent_node;
vector<int> rank_val;
vector<Edge> A; // The set A that will gather the MST edges

void initGraph(Graph &G, int V, int E) {
    G.V = V;
    G.E = E;
    G.edges.clear();
}

void initGlobalArrays(int V) {
    parent_node.assign(V, 0);
    rank_val.assign(V, 0);
    A.clear();
}

// Disjoint-Set structure functions (CLRS style)
void Make_Set(int x) {
    parent_node[x] = x;
    rank_val[x] = 0;
}

int Find_Set(int x) {
    if (x != parent_node[x]) {
        // Path compression
        parent_node[x] = Find_Set(parent_node[x]); 
    }
    return parent_node[x];
}

void Link(int x, int y) {
    // Union by rank
    if (rank_val[x] > rank_val[y]) {
        parent_node[y] = x;
    } else {
        parent_node[x] = y;
        if (rank_val[x] == rank_val[y]) {
            rank_val[y]++;
        }
    }
}

void Union(int x, int y) {
    Link(Find_Set(x), Find_Set(y));
}

// Comparator to sort edges in non-decreasing order of weight
bool compareEdges(const Edge &a, const Edge &b) {
    return a.weight < b.weight;
}

// MST-KRUSKAL(G, w)
void MST_Kruskal(Graph &G) {
    int V = G.V;
    initGlobalArrays(V);

    // 1. A = empty set (handled in initGlobalArrays)
    
    // 2. for each vertex v in G.V
    for (int v = 0; v < V; v++) {
        // MAKE-SET(v)
        Make_Set(v);
    }

    // 3. sort the edges of G.E into nondecreasing order by weight w
    sort(G.edges.begin(), G.edges.end(), compareEdges);

    // 4. for each edge (u, v) in G.E, taken in nondecreasing order by weight
    for (const Edge& edge : G.edges) {
        // 5. if FIND-SET(u) != FIND-SET(v)
        if (Find_Set(edge.u) != Find_Set(edge.v)) {
            // 6. A = A U {(u, v)}
            A.push_back(edge);
            // 7. UNION(u, v)
            Union(edge.u, edge.v);
        }
    }
    // 8. return A (In our case, the global array A now contains the MST)
}

// Separate function for printing the constructed MST
void printMST() {
    cout << "Edges in the Minimum Spanning Tree (Kruskal's):\n";
    int total_weight = 0;
    for (const Edge& edge : A) {
        cout << edge.u << " - " << edge.v << " \tWeight: " << edge.weight << "\n";
        total_weight += edge.weight;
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
    initGraph(G, V, E);

    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G.edges.push_back({u, v, w});
    }

    MST_Kruskal(G);
    printMST();

    return 0;
}
