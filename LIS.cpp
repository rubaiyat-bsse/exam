#include<bits/stdc++.h>
using namespace std;

vector<int> LIS(vector<int>& a){
    int n = a.size();
    vector<int> dp(n,1), parent(n,-1);

    int bestLen = 1, bestEnd = 0;

    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++){
            if(a[j] < a[i] && dp[j]+1 > dp[i]){
                dp[i] = dp[j]+1;
                parent[i] = j;
            }
        }
        if(dp[i] > bestLen){
            bestLen = dp[i];
            bestEnd = i;
        }
    }

    // backtrack
    vector<int> lis;
    for(int cur = bestEnd; cur != -1; cur = parent[cur])
        lis.push_back(a[cur]);

    reverse(lis.begin(), lis.end());
    return lis;
}

int main(){
    int n; cin>>n;
    vector<int> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    vector<int> lis = LIS(a);
    for(int x: lis) cout<<x<<" ";
}
