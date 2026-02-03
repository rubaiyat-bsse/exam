#include<bits/stdc++.h>
using namespace std;

#define M 4
#define N 5


vector<vector<int>> arr = {{3,2,5,4,8},
                           {5,7,5,6,1},
                           {4,4,6,2,3},
                           {2,8,9,5,8}};

                           
vector<vector<int>> calcDP(){
    vector<vector<int>> dp(M+1, vector<int>(N+2));

    for(int i=1; i<N+1; i++) dp[0][i]=0;

    for(int i=0; i<=M; i++) {
        dp[i][0] = INT_MAX;
        dp[i][N+1] = INT_MAX;
    }

    for(int i=1; i<=M; i++){
        for(int j=1; j<=N; j++){
            dp[i][j] = arr[i-1][j-1]+ min({dp[i-1][j-1], dp[i-1][j], dp[i-1][j+1]});
        }
    }

    

    return dp;
}

void backTrack(vector<vector<int>>& dp){

    int minimum=INT_MAX;
    int minIndx;

    for(int i=1; i<=N; i++){
        if(dp[M][i] < minimum){
            minimum = dp[M][i];
            minIndx = i;
        }
    }

    cout<<dp[M][minIndx]<<" ";
    for(int i=M-1; i>0; i--){
        cout<<min({dp[i][minIndx-1], dp[i][minIndx], dp[i][minIndx+1]})<<" ";
    }
    cout<<endl;

    

}

int main(){
    vector<vector<int>> dp = calcDP();

    cout<<endl<<"DP ARRAY"<<endl<<endl;

    for(int i=1; i<=M; i++){
        for(int j=1; j<=N; j++){
            cout<<dp[i][j]<<" ";
        }
        cout<<endl;
    }

    cout<<endl<<"BACK TRACKING PATH"<<endl;
    backTrack(dp);
}