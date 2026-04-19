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
        if(color[v] == GREY){
            cout << "Back Edge: " << u << " -> " << v << endl;
        }
        else if(color[v] == BLACK && dist[u] < dist[v]){
            cout << "Forward Edge: " << u << " -> " << v << endl;
        }
        else if(color[v] == BLACK && dist[u] > dist[v]){
            cout << "Cross Edge: " << u << " -> " << v << endl;
        }
        if(color[v] == WHITE){
            cout << "Tree Edge: " << u << " -> " << v << endl;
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

void PrintTree(Graph &G){
    vector<vector<int>> children(G.V);
    vector<int> roots;

    for(int v = 0; v < G.V; v++){
        int p = parent[v];
        if(p == -1){
            roots.push_back(v);
        }else{
            children[p].push_back(v);
        }
    }

    for(int r : roots){
        cout << "Tree rooted at " << r << ":";
        for(int v : children[r]){
            cout << " " << v;
        }
        cout << endl;
    }
}





int main(){
    int V, E;
    cin>> V >> E;
    Graph G;
    initGraph(G, V);

    for(int i=0; i<E; i++){
        int u, v;
        cin >> u >> v;
        G.adjList[u].push_back(v);
    }
    DFS(G);

    PrintDFSResult(G);
    PrintTree(G);
}