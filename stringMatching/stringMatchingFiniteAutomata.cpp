#include<bits/stdc++.h>
using namespace std;

void FiniteAutomatonMatcher(string T, string P, vector<vector<int>>& transitionFunction, vector<char>& alphabet){
    int n = T.length();
    int m = P.length();
    int q = 0;
    
    for(int i=0; i<n; i++){
        // find index of T[i] in alphabet
        int charIndex = 0;
        for(int j=0; j<alphabet.size(); j++){
            if(alphabet[j] == T[i]){
                charIndex = j;
                break;
            }
        }
        q = transitionFunction[q][charIndex];
        
        if(q == m){
            int s = i - m + 1;
            cout << "Pattern occurs with shift " << s << endl;
        }
    }
}

vector<vector<int>> ComputeTransitionFunction(string P, vector<char>& alphabet){
    int m = P.length();
    int alphabetSize = alphabet.size();
    vector<vector<int>> delta(m+1, vector<int>(alphabetSize));
    
    for(int q=0; q<=m; q++){
        for(int a=0; a<alphabetSize; a++){
            int k = min(m, q+1);
            
            // Repeat: k <- k-1 until Pk is a suffix of Pqa
            while(k > 0){
                // Check if P[0..k-1] is a suffix of P[0..q-1] + alphabet[a]
                bool isSuffix = true;
                
                // Build Pq + a (P[0..q-1] + alphabet[a])
                string Pqa = P.substr(0, q) + alphabet[a];
                string Pk = P.substr(0, k);
                
                // Check if Pk is a suffix of Pqa
                if(Pqa.length() >= Pk.length()){
                    for(int i=0; i<k; i++){
                        if(Pqa[Pqa.length() - k + i] != Pk[i]){
                            isSuffix = false;
                            break;
                        }
                    }
                    if(isSuffix) break;
                }
                k--;
            }
            delta[q][a] = k;
        }
    }
    return delta;
}


int main(){
    string T, P;
    cout << "Enter text: ";
    cin >> T;
    cout << "Enter pattern: ";
    cin >> P;
    
    // Create alphabet from unique characters in pattern and text
    set<char> uniqueChars;
    for(char c : T) uniqueChars.insert(c);
    for(char c : P) uniqueChars.insert(c);
    
    vector<char> alphabet(uniqueChars.begin(), uniqueChars.end());
    
    // Compute transition function
    vector<vector<int>> transitionFunction = ComputeTransitionFunction(P, alphabet);
    
    // Match using finite automaton
    FiniteAutomatonMatcher(T, P, transitionFunction, alphabet);
    
    return 0;
}