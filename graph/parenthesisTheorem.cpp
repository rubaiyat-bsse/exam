#include<bits/stdc++.h>
using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

struct Graph{
    int V;
    vector<vector<int>> adjList;
};

vector<int> color, parent, dist, finish;

int timer = 0;

void initGraph(Graph &G, int V){
    G.V = V;
    G.adjList.assign(V, vector<int>());
}

void initGlobalArray(int V){
    color.assign(V, WHITE);
    parent.assign(V, -1);
    dist.assign(V, INT_MAX);
    finish.assign(V, INT_MAX);
}

void DFS_Visit(int u, Graph &G){
    color[u] = GREY;
    timer++;
    dist[u] = timer;

    for(int v : G.adjList[u]){
        if(color[v] == WHITE){
            parent[v] = u;
            DFS_Visit(v, G);
        }
    }
    color[u] = BLACK;
    timer++;
    finish[u] = timer;   
}

void DFS(Graph &G){

    initGlobalArray(G.V);
    
    for(int u=0; u<G.V; u++){
        if(color[u]==WHITE){
            DFS_Visit(u, G);
        }
    }

}


void PrintDFSResult(Graph &G){
    for(int i=0; i<G.V; i++){
        cout << "Vertex: " << i << "\tDiscovery Time: " << dist[i] << "\tFinish Time: " << finish[i] << "\tParent: " << parent[i] << endl;
    }
}

// void PrintTree(Graph &G){
//     vector<vector<int>> children(G.V);
//     vector<int> roots;

//     for(int v = 0; v < G.V; v++){
//         int p = parent[v];
//         if(p == -1){
//             roots.push_back(v);
//         }else{
//             children[p].push_back(v);
//         }
//     }

//     for(int r : roots){
//         cout << "Tree rooted at " << r << ":";
//         for(int v : children[r]){
//             cout << " " << v;
//         }
//         cout << endl;
//     }
// }

/*
 PARENTHESIS THEOREM
   in any DFS of a graph G, for all u,v exactly one of the following holds.
   
   1. {d[u], f[u]} disjoint {d[v], f[v]} means neither of u and v is a descendent of each other
   2. {d[u], f[u]} subset equal {d[v], f[v]} means u is a descendent of v.
*/

bool isDescendent(int ancestor, int descendent){
    return dist[ancestor]<dist[descendent] && finish[descendent]<finish[ancestor];
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int V, E;
    if (!(cin >> V >> E)) return 0;
    
    Graph G;
    initGraph(G, V);

    // Assuming a directed graph here (typical when analyzing general DFS parenthesis structure)
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        G.adjList[u].push_back(v); 
    }

    // Run DFS to populate dist (discovery) and finish times
    DFS(G);

    cout << "--- DFS Intervals (discovery/finish times) ---\n";
    PrintDFSResult(G);

    int Q;
    if (cin >> Q) {
        cout << "\n--- Answering " << Q << " queries (u v) ---\n";
        while (Q--) {
            int u, v;
            cin >> u >> v;
            
            cout << "Query (" << u << ", " << v << "): ";
            if (isDescendent(u, v)) {
                cout << "Vertex " << v << " IS a proper descendent of Vertex " << u << "\n";
            } else if (isDescendent(v, u)) {
                cout << "Vertex " << u << " IS a proper descendent of Vertex " << v << "\n";
            } else {
                cout << "Neither is a descendent of the other (disjoint intervals)\n";
            }
        }
    }

    return 0;
}




