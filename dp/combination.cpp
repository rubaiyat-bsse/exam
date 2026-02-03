#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> memo;

//top down
void init(int n, int r){
    memo.assign(n+1, vector<int>(r+1, -1));
}

int comb(int n, int r){
    if(memo[n][r]!=-1) return memo[n][r];

    if(r==n||r==0) return memo[n][r]=1;

    else return memo[n][r]=comb(n-1,r-1)+comb(n-1,r);
}

//bottom up

int combBottomUp(int n, int r){
    vector<vector<int>> dp(n+1, vector<int>(r+1));
    for(int i=0; i<=n; i++){
        for(int j=0; j<=min(i,r); j++){ //min(i, r)? bcz no need to compute dp[i][j] for j > i since C(i, j) = 0.
            if(j==1) dp[i][j] = i;
            else if(j==0 || j==i) dp[i][j] = 1;
            else dp[i][j] = dp[i-1][j-1] + dp[i-1][j];
        }
    }
    return dp[n][r];
}





