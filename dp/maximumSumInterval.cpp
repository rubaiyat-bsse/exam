#include<bits/stdc++.h>
using namespace std;

vector<int> maxSumInterval(vector<int>& a){
    int n = a.size();
    vector<int> dp(n), start(n);

    dp[0] = a[0];
    start[0] = 0;

    int best = a[0], bestL = 0, bestR = 0;

    for(int i=1;i<n;i++){
        if(dp[i-1] + a[i] > a[i]){
            dp[i] = dp[i-1] + a[i];
            start[i] = start[i-1];
        } else {
            dp[i] = a[i];
            start[i] = i;
        }

        if(dp[i] > best){
            best = dp[i];
            bestL = start[i];
            bestR = i;
        }
    }

    return {best, bestL, bestR};
}

int main(){
    int n; cin>>n;
    vector<int> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    auto res = maxSumInterval(a);
    cout<<"Max Sum = "<<res[0]<<"\n";
    cout<<"Interval: "<<res[1]<<" to "<<res[2]<<"\n";
}
