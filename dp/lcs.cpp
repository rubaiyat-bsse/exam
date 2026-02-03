#include <bits/stdc++.h>
using namespace std;

string getLCS(string X, string Y) {
    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));


    for(int i=1; i<=m; i++){
        for(int j=1; j<=n; j++){
            if(X[i-1] == Y[j-1])
                dp[i][j] = 1 + dp[i-1][j-1];    
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }

    
    int i = m, j = n;
    string lcs = "";

    while(i > 0 && j > 0) {
        if(X[i-1] == Y[j-1]) {
            lcs.push_back(X[i-1]);
            i--; j--; 
        }
        else if(dp[i-1][j] > dp[i][j-1])
            i--; 
        else
            j--; 
    }

    reverse(lcs.begin(), lcs.end()); 
    return lcs;
}

int main() {
    string X = "ABCBDAB";
    string Y = "BDCAB";
    cout << getLCS(X, Y)<<endl;
}
