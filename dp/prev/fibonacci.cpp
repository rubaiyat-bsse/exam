#include<bits/stdc++.h>
using namespace std;

//top-down
vector<int> memo;

void fiboInit(int n){
    memo.assign(n+1, -1);
}

int fiboTopDown(int n){

    if(memo[n]>=0) return memo[n]; //because it'll check if the value for the number is precalculated already or not
    if(n<=1) memo[n]=n;
    else memo[n]=fiboTopDown(n-1)+fiboTopDown(n-2);

    return memo[n];
}

//bottom-up

int fiboBottomUp(int n){
    vector<int> dp(n+1);
    for(int i=0; i<=n; i++){
        if(i<=1) dp[i]=i;
        else dp[i] = dp[i-1]+dp[i-2];
    }
    return dp[n];
}


int main() {
    int n = 5;
    fiboInit(n-1);
    cout << fiboTopDown(n-1);
}

