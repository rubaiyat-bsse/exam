#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Edge {
    int u;
    int v;
    int weight;
};

struct Graph {
    int V;
    int E;
    vector<Edge> edges;
};

// Global arrays for tracking shortest paths
vector<int> dist;
vector<int> parent;

void initGraph(Graph &G, int V, int E) {
    G.V = V;
    G.E = E;
    G.edges.clear();
}

void initGlobalArrays(int V) {
    dist.assign(V, INT_MAX);
    parent.assign(V, -1);
}

// INITIALIZE-SINGLE-SOURCE(G, s)
void INITIALIZE_SINGLE_SOURCE(const Graph &G, int s) {
    initGlobalArrays(G.V);
    dist[s] = 0;
}

// RELAX(u, v, w)
void RELAX(int u, int v, int w) {
    if (dist[u] != INT_MAX && dist[v] > dist[u] + w) {
        dist[v] = dist[u] + w;
        parent[v] = u;
    }
}

// BELLMAN-FORD(G, w, s)
bool BellmanFord(const Graph &G, int s) {
    // 1. INITIALIZE-SINGLE-SOURCE(G, s)
    INITIALIZE_SINGLE_SOURCE(G, s);

    // 2. for i = 1 to |G.V| - 1
    for (int i = 1; i <= G.V - 1; i++) {
        // for each edge (u, v) in G.E
        for (const Edge& edge : G.edges) {
            // RELAX(u, v, w)
            RELAX(edge.u, edge.v, edge.weight);
        }
    }

    // 3. for each edge (u, v) in G.E
    for (const Edge& edge : G.edges) {
        int u = edge.u;
        int v = edge.v;
        int weight = edge.weight;

        // if d[v] > d[u] + w(u, v)
        if (dist[u] != INT_MAX && dist[v] > dist[u] + weight) {
            return false; // return FALSE (negative-weight cycle exists)
        }
    }

    return true; // return TRUE
}

vector<int> path;

void BuildPath(int s, int v) {
    if (v == s) {
        path.push_back(s);
    } else if (parent[v] == -1) {
        path.push_back(-1); // Indication of no path
    } else {
        BuildPath(s, parent[v]);
        path.push_back(v);
    }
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
        // Directed graph
        G.edges.push_back({u, v, w});
    }

    int src;
    if (!(cin >> src)) return 0;

    bool hasNoNegativeCycle = BellmanFord(G, src);

    if (hasNoNegativeCycle) {
        cout << "Shortest distances from source " << src << ":\n";
        for (int i = 0; i < V; i++) {
            if (dist[i] == INT_MAX)
                cout << "Vertex " << i << ": INF\n";
            else
                cout << "Vertex " << i << ": " << dist[i] << "\n";
        }
    } else {
        cout << "Graph contains a negative-weight cycle reachable from the source!\n";
    }

    return 0;
}
