#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> editDistance(string &X, string &Y){
    int n = X.size(), m = Y.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1));

    for(int i=0;i<=n;i++) dp[i][0] = i;
    for(int j=0;j<=m;j++) dp[0][j] = j;

    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(X[i-1]==Y[j-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
        }
    }
    return dp;
}

vector<string> backtrack(vector<vector<int>>&dp, string &X, string &Y){
    int i = X.size(), j = Y.size();
    vector<string> ops;

    while(i>0 || j>0){
        if(i>0 && j>0 && X[i-1]==Y[j-1]){
            i--; j--;
        }
        else if(i>0 && j>0 && dp[i][j] == dp[i-1][j-1]+1){
            ops.push_back("Replace");
            i--; j--;
        }
        else if(i>0 && dp[i][j] == dp[i-1][j]+1){
            ops.push_back("Delete");
            i--;
        }
        else{
            ops.push_back("Insert");
            j--;
        }
    }

    reverse(ops.begin(), ops.end());
    return ops;
}

int main(){
    string X,Y;
    cin>>X>>Y;

    auto dp = editDistance(X,Y);
    cout<<"Edit Distance = "<<dp[X.size()][Y.size()]<<"\n";

    auto ops = backtrack(dp,X,Y);
    for(string s: ops) cout<<s<<"\n";
}
