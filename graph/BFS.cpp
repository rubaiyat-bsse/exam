#include<bits/stdc++.h>
using namespace std;

#define WHITE 0
#define GREY 1
#define BLACK 2

typedef struct{
    int V;
    vector<vector<int>> adjMatrix;
    vector<vector<int>> adjList;

} Graph;

vector<int> color, parent, dist;

void initGraph(Graph &G, int V){
    G.V = V;
    G.adjMatrix.assign(V, vector<int>(V,0));
    G.adjList.assign(V, vector<int>());   
}

void initGlobalArray(int V){
    color.assign(V, WHITE);
    parent.assign(V, -1);
    dist.assign(V, INT_MAX);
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
        for(int v=0; v<G.V; v++){
            if(G.adjMatrix[u][v]==1 && color[v]==WHITE){
                color[v]=GREY;
                dist[v]=dist[u]+1;
                parent[v]=u;
                Q.push(v);
            }
        }
        color[u] = BLACK;
    }
}

void BFS_adjList(){
    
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

int main(){
    int V, E;
    cin>>V>>E;
    
    Graph G;
    initGraph(G,V);
    
    for(int i = 0; i < E; i++){
        int u,v;
        cin>>u>>v;
        G.adjMatrix[u][v] = 1;
        G.adjMatrix[v][u] = 1;
    }
    
    int source = 0;
    BFS(G,source);
    
    cout <<"Distances from vertex "<< source << ":\n";
    for(int i = 0; i < V; i++){
        if(dist[i] == INT_MAX)
            cout << "Vertex " << i << ": INF (unreachable)\n";
        else
            cout << "Vertex " << i << ": " << dist[i] << "\n";
    }
    
    cout << "\nShortest paths from vertex " << source << ":\n";
    for(int i = 0; i<V; i++){
        path.clear();
        BuildPath(source,i);
        cout << "Path to " << i << ": ";
        if(path[0] == -1){
            cout << "No path\n";
        }
        else{
            for(int j = 0; j < path.size(); j++){
                cout << path[j];
                if(j < path.size() - 1) cout << " -> ";
            }
            cout << "\n";
        }
    }
    
    return 0;
}