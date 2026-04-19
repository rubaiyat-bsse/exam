#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> matrixChain(vector<int>& p, vector<vector<int>>& split){
    int n = p.size()-1;
    vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
    split.assign(n+1, vector<int>(n+1, 0));

    for(int len=2; len<=n; len++){
        for(int i=1; i+len-1<=n; i++){
            int j = i+len-1;
            dp[i][j] = INT_MAX;

            for(int k=i; k<j; k++){
                int cost = dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j];
                if(cost < dp[i][j]){
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }
    return dp;
}

void printOrder(int i, int j, vector<vector<int>>& split){
    if(i==j){
        cout<<"A"<<i;
        return;
    }
    cout<<"(";
    printOrder(i, split[i][j], split);
    printOrder(split[i][j]+1, j, split);
    cout<<")";
}

int main(){
    int n; cin>>n;
    vector<int> p(n+1);
    for(int i=0;i<=n;i++) cin>>p[i];

    vector<vector<int>> split;
    auto dp = matrixChain(p, split);

    cout<<"Min Cost = "<<dp[1][n]<<"\n";
    printOrder(1,n,split);
}
