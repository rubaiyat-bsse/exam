#include<bits/stdc++.h>
using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

typedef struct{
    int V;
    vector<vector<int>> adjMatrix;
} Graph;

vector<int> color, parent, dist;

void initGraph(Graph &G, int V){
    G.V = V;
    // 1-based indexing
    G.adjMatrix.assign(V + 1, vector<int>(V + 1, 0));  
}

void initGlobalArray(int V){
    color.assign(V + 1, WHITE);
    parent.assign(V + 1, -1);
    dist.assign(V + 1, INT_MAX);
}

void BFS(Graph &G, int s){
    initGlobalArray(G.V);
    
    color[s] = GREY;
    dist[s]=0;
    parent[s] = -1;
    
    queue<int> Q;
    Q.push(s);

    while(!Q.empty()){
        int u = Q.front();
        Q.pop();
        for(int v=1; v<=G.V; v++){
            if(G.adjMatrix[u][v]>0 && color[v]==WHITE){
                color[v]=GREY;
                dist[v]=dist[u]+1;
                parent[v]=u;
                Q.push(v);
            }
        }
        color[u] = BLACK;
    }
}

vector<int> path;

void BuildPath(int s, int v){
    if(v==s) path.push_back(s);
    else if(parent[v]==-1){
        path.push_back(-1);
    }
    else{
        BuildPath(s, parent[v]);
        path.push_back(v);
    }
}

// Edmonds-Karp Max Flow
int maxFlow(Graph &G, int s, int t){
    int totalFlow=0;

    while(1){
        BFS(G,s);

        if(parent[t]==-1) break;

        path.clear();
        BuildPath(s,t);

        int pathFlow = INT_MAX;

        for(int i=0; i<path.size()-1; i++){
            int u=path[i];
            int v=path[i+1];
            pathFlow = min(pathFlow, G.adjMatrix[u][v]);
        }

        for(int i=0; i<path.size()-1; i++){
            int u=path[i];
            int v=path[i+1];
            G.adjMatrix[u][v]-=pathFlow;
            G.adjMatrix[v][u]+=pathFlow;
        }
        totalFlow+=pathFlow;

    }
    return totalFlow;
}

int bipartiteMatching(const vector<int>& left_set, const vector<int>& right_set, const vector<pair<int, int>>& edges) {
    int L = left_set.size();
    int R = right_set.size();
    int total_V = L + R + 2; 
    int supersource = total_V - 1;
    int supersink = total_V;

    Graph G;
    initGraph(G, total_V);

    unordered_map<int, int> mapped_idx;

    // Map each node in the left set to an internal index from 1 to L
    // and connect supersource to these mapped nodes
    for (int i = 0; i < L; i++) {
        int u = left_set[i];
        mapped_idx[u] = i + 1;
        G.adjMatrix[supersource][mapped_idx[u]] = 1;
    }

    // Map each node in the right set to an internal index from L+1 to L+R
    // and connect these mapped nodes to the supersink
    for (int i = 0; i < R; i++) {
        int v = right_set[i];
        mapped_idx[v] = L + i + 1;
        G.adjMatrix[mapped_idx[v]][supersink] = 1;
    }

    // Connect the bipartite edges using their mapped internal indices
    for (auto& edge : edges) {
        int u = edge.first;
        int v = edge.second; 
        
        // Ensure both u and v actually exist in our sets before adding to adjacency matrix
        if (mapped_idx.count(u) && mapped_idx.count(v)) {
            G.adjMatrix[mapped_idx[u]][mapped_idx[v]] = 1;
        }
    }

    int flow = maxFlow(G, supersource, supersink);

    cout << "Matched Edges:\n";
    for (auto& edge : edges) {
        int u = edge.first;
        int v = edge.second; 
        
        if (mapped_idx.count(u) && mapped_idx.count(v)) {
            int internal_u = mapped_idx[u];
            int internal_v = mapped_idx[v];
            
            // In the residual graph, if an edge was used, its reverse edge capacity 
            // will be increased by the flow (which is 1 for bipartite matching).
            if (G.adjMatrix[internal_v][internal_u] == 1) {
                cout << u << " - " << v << "\n";
            }
        }
    }

    return flow;
}

int main(){
    int L, R;
    
    // Read the number of nodes in the first vertex set, followed by the nodes
    if (!(cin >> L)) return 0;
    vector<int> left_set(L);
    for (int i = 0; i < L; i++) {
        cin >> left_set[i];
    }

    // Read the number of nodes in the second vertex set, followed by the nodes
    if (!(cin >> R)) return 0;
    vector<int> right_set(R);
    for (int i = 0; i < R; i++) {
        cin >> right_set[i];
    }
    
    // Read number of edges
    int E;
    if (!(cin >> E)) return 0;

    vector<pair<int, int>> edges;
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        edges.push_back({u, v});
    }

    int matching = bipartiteMatching(left_set, right_set, edges);
    cout << "Maximum Bipartite Matching: " << matching << "\n";

    return 0;
}