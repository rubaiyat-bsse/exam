#include <iostream>
#include <vector>

using namespace std;

// GREEDY-ACTIVITY-SELECTOR(s, f)
// As defined in CLRS (Introduction to Algorithms)
// Assumes the input arrays s and f are already sorted by finish times:
// f[0] <= f[1] <= ... <= f[n-1]
void greedyActivitySelector(const vector<int>& s, const vector<int>& f) {
    int n = s.size();
    
    // A represents the set of selected activities
    vector<int> A;
    
    // The first activity is always selected in the greedy choice
    A.push_back(0); 
    int k = 0; // index of the last selected activity

    for (int m = 1; m < n; m++) {
        // If the start time of this activity is greater than or equal
        // to the finish time of the previously selected activity
        if (s[m] >= f[k]) {
            A.push_back(m);
            k = m;
        }
    }

    // Print the selected activities
    cout << "Selected activities: ";
    for (int i = 0; i < A.size(); i++) {
        cout << "a" << A[i] + 1 << " "; // +1 to match 1-based indexing in CLRS text
    }
    cout << endl;
}

int main() {
    // Example from CLRS Figure 16.1
    // Activities (1 to 11), with a dummy 0th index if using 1-based indexing.
    // Here we use 0-based indexing for C++ vectors.
    vector<int> s = {1, 3, 0, 5, 3, 5, 6, 8, 8, 2, 12};
    vector<int> f = {4, 5, 6, 7, 9, 9, 10, 11, 12, 14, 16};

    greedyActivitySelector(s, f);

    return 0;
}
