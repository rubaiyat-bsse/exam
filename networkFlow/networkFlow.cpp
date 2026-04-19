// 1 based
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

// edmonds karp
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

int main(){
    int V,E;
    cin>>V>>E;

    Graph G;
    initGraph(G,V);

    for(int i=0; i<E; i++){
        int u,v,c;
        cin>>u>>v>>c;
        G.adjMatrix[u][v]=c;
    }

    int source, sink;
    cin>>source>>sink;
    
    int flow = maxFlow(G,source,sink);
    cout<<"maxflow: "<<flow<<endl;
}