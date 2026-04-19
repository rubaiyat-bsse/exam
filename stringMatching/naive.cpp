#include<bits/stdc++.h>
using namespace std;

int main(){
    string T, P;
    cin>>T>>P;

    int n = T.size();
    int m = P.size();

    for(int i=0; i<n-m+1; i++){
        bool match=true;
        for(int j=0; j<m; j++){
            if(T[i+j]!=P[j]){
                match=false;
                break;
            }
        }
        if(match) cout<<"match found at index "<<i<<endl;
    }
    return 0;
}