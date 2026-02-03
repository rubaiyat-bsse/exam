#include<bits/stdc++.h>
using namespace std;

int arr[]={2,3,7,5,10,8,8,9,6,12};
int dp[sizeof(arr)/sizeof(int)];
// vector<int> loc;

int calcValue(int n){
    if(n==1) return arr[0];
    else if(n==2){
        return max(arr[0], arr[1]);
        // if(arr[0]<=arr[1]) loc.push_back(1);
        // else loc.push_back(0);
    } 
    else {
        return max(dp[n-1], arr[n]+dp[n-2]);
        
    } 
}

void calcDP(){
    dp[0]=arr[0];
    
    for(int i=1; i<sizeof(arr)/sizeof(int); i++){
        dp[i]=calcValue(i);
    }
}

int main(){
    calcDP();
    // cout<<dp[sizeof(arr)/sizeof(int)-1]<<endl;
    for(int i=0; i<sizeof(arr)/sizeof(int); i++){
        cout<<dp[i]<<" ";
    }
}