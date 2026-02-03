#include <bits/stdc++.h>
using namespace std;

vector<string> getLCS(vector<string> &X, vector<string> &Y) {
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
    vector<string> lcs;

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

string readFile(string filename) {
    FILE *fp = fopen(filename.c_str(), "r");
    if (fp == NULL) {
        cout<<"error opening file"<<endl;
        exit(1);
    }

    string content = "";
    int ch;

    while ((ch = fgetc(fp)) != EOF) {
        content.push_back((char)ch);
    }

    fclose(fp);
    return content;
}

vector<string> makeToken(string &str){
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
    string str1 = readFile("file1.txt");
    string str2 = readFile("file2.txt");
    
    vector<string> list1 = makeToken(str1);
    vector<string> list2 = makeToken(str2);

    vector<string> lcs = getLCS(list1, list2);

    for(string l: lcs){
        cout<<l<<endl;
    }
}