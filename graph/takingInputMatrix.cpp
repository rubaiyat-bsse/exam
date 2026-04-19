#include<iostream>
using namespace std;

int main()
{
    int v; //number of vertex
    int e; //number of edge

    cin>>v>>e;
    
    //we take the input with adjoint matrix
    int adj[v][v];

    //initializing everything with 0 cause we got a lotta 0's to put
    for (int i = 0; i < v; i++)
    {
        for (int j = 0; j < v; j++)
        {
            adj[i][j]=0;
        }
    }

    //this id for undirected simple graph btw
    //taking edges as input
    for (int i = 0; i < e; i++)
    {
        int x,y;
        cin>>x>>y;
        adj[x][y]=1;
        adj[y][x]=1;
    }

    //for weighted graph
    
    // for (int i = 0; i < m; i++)
    // {
    //     int x,y,w;
    //     cin>>x>>y>>w;
    //     adj[x][y]=w;
    //     adj[y][x]=w;
    // }


    //printing the adjoint matrix
    for (int i = 0; i < v; i++)
    {
        for(int j=0;j<v;j++)
        {
            cout<<adj[i][j]<<" ";
        }
        cout<<endl;
    }
}