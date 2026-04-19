#include<bits/stdc++.h>
using namespace std;



void Finite_Automaton_Matcher(string Text, string Pattern, vector<vector<int>>& TransitionFunction){
    int n = Text.length();
    int m = Pattern.length();
    int q =0;
    for(int i=0; i<n; i++){
        q = TransitionFunction[q][Text[i]];
        if(q == m){
            
        }
    }
}

int main(){

}