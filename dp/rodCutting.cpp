#include <iostream>
#include <vector>
#include <climits>

using namespace std;

// EXTENDED-BOTTOM-UP-ROD-CUTTING(p, n)
// Takes the price array p and the rod length n.
// Computes maximum revenue r[j] and optimal first cut size s[j] for each size j <= n.
void Extended_Bottom_Up_Rod_Cutting(const vector<int>& p, int n, vector<int>& r, vector<int>& s) {
    r[0] = 0;
    for (int j = 1; j <= n; j++) {
        int q = INT_MIN;
        for (int i = 1; i <= j; i++) {
            // p[i] represents price of piece of length i
            if (q < p[i] + r[j - i]) {
                q = p[i] + r[j - i];
                // s[j] holds the optimal size of the first piece to cut off
                s[j] = i;
            }
        }
        r[j] = q;
    }
}

// PRINT-CUT-ROD-SOLUTION(p, n)
void Print_Cut_Rod_Solution(const vector<int>& p, int n) {
    // r[0..n] and s[0..n]
    vector<int> r(n + 1, 0); 
    vector<int> s(n + 1, 0); 

    Extended_Bottom_Up_Rod_Cutting(p, n, r, s);
    
    cout << "Maximum Revenue: " << r[n] << "\n";
    cout << "Optimal pieces: ";
    
    int remaining_length = n;
    while (remaining_length > 0) {
        cout << s[remaining_length] << " ";
        remaining_length = remaining_length - s[remaining_length];
    }
    cout << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; 
    // Read the target length of rod we want to cut
    if (!(cin >> n)) return 0;
    
    int k; 
    // Read the maximum size for which we have a set price
    cin >> k;
    
    // Create 1-based price array. p[0] is strictly 0.
    vector<int> p(max(n, k) + 1, 0); 
    for (int i = 1; i <= k; i++) {
        cin >> p[i];
    }

    Print_Cut_Rod_Solution(p, n);

    return 0;
}
