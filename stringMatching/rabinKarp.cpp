#include<bits/stdc++.h>
using namespace std;

#define d 256 // size of alphabet (ASCII)
#define q 101 // prime number

void rabinKarp(string text, string pattern){
    int n = text.length();
    int m = pattern.length();

    int p = 0;  // hash of the pattern
    int t = 0;  // hash of the current text window 
    int h = 1;

    // h = d^(m-1) % q
    for(int i=0; i<m-1; i++) 
        h = (h*d) % q;

    for(int i=0; i<m ; i++){
        p = (d*p + pattern[i]) % q;
        t = (d*t + text[i]) % q;
    }

    for(int s=0; s < n-m+1; s++){
        if(p==t){
            bool match = true;

            for(int j=0; j<m; j++){
                if(text[s+j] != pattern[j]){
                    match = false;
                    break;
                }
            }

            if(match) cout<< "pattern found at index "<<s<<endl;
        }

        //computing next window
        if(s<n-m){
            t = (d * (t - text[s]*h) + text[s+m]) % q;
            if(t<0) t+=q;
        }
    }

}

int main(){
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABC";

    rabinKarp(text, pattern);
}