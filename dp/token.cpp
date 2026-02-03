#include <bits/stdc++.h>
using namespace std;



vector<string> makeToken(string str){
    string currentToken = "";
    
    vector<string> tokens;

    for(int i=0; i<str.length(); i++){

        if(str[i]==' '){
            if(!currentToken.empty()){
                tokens.push_back(currentToken);
                currentToken.clear();
            }
        }
        else currentToken.push_back(str[i]);
    }
    if(!currentToken.empty()) tokens.push_back(currentToken);
    
    return tokens;
}

int main(){
    string str ;
    getline(cin, str);
    makeToken(str);
    for(int i=0; i<tokens.size(); i++){
        cout<<tokens[i]<<endl;
    }
}