#include<bits/stdc++.h>
using namespace std;

struct Graph{
    int V;
    vector<vector<pair<int, int>>> adj;
};

//global arrays
vector<int> dist;
vector<int> parent;
priority_queue<int> Q;

void INITIALIZE_SINGLE_SOURCE(int V, int src){
    dist.assign(V, INT_MAX);
    parent.assign(V, -1);

    parent[src]=0;
}

void Dijkstra(){}

