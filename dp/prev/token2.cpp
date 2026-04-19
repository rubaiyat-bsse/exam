#include <bits/stdc++.h>
using namespace std;

int main(){
    string word;
    vector<string> tokens;

    while(cin >> word){  
        tokens.push_back(word);
    }

    for(string w : tokens) cout<< w <<endl;
}
