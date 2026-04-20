#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// Recursive function to print the interval based on the Predecessor array
void PrintMaxSumInterval(const vector<int>& A, const vector<int>& Prev, int i) {
    if (i <= 0) return; // Base case for 1-based logic
    
    if (Prev[i] > 0) {
        PrintMaxSumInterval(A, Prev, Prev[i]);
    }
    cout << A[i] << " ";
}

void MaxSumInterval(const vector<int>& A, int n) {
    // We use n+1 to simulate 1-based indexing from CLRS
    vector<int> Sum(n + 1, 0);
    vector<int> Prev(n + 1, 0);
    
    int max_val = INT_MIN;
    int best_i = 0;

    for (int i = 1; i <= n; i++) {
        // Line 3-7 from your image logic:
        // Check if extending the previous sum is better than starting fresh
        if (Sum[i-1] + A[i] > A[i]) {
            Sum[i] = Sum[i-1] + A[i];
            Prev[i] = i - 1;
        } else {
            Sum[i] = A[i];
            Prev[i] = 0;
        }

        // Track the global maximum
        if (Sum[i] > max_val) {
            max_val = Sum[i];
            best_i = i;
        }
    }

    
    if(max_val>0) cout << "The maximum winning streak is " << max_val <<"."<< endl;
    else cout<<"Losing streak."<<endl;
    // cout << "Interval Elements: ";
    // PrintMaxSumInterval(A, Prev, best_i);
    // cout << endl;
}

int main() {
    // A[0] is a dummy value to keep the array 1-indexed for CLRS style
    while(1){
        int n;
        cin>>n;

        if(n==0) return 0;

        vector<int> A(n+1, 0);

        for(int i=1; i<=n; i++){
            cin>>A[i];
        }

        MaxSumInterval(A, n);
    }
    

}