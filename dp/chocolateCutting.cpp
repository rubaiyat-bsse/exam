#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Cut {
    char dir; // 'N' for None, 'H' for Horizontal, 'V' for Vertical
    int pos;  // At what index the cut is made
};

// EXTENDED-BOTTOM-UP-CHOCOLATE-CUTTING(p, M, N)
// Computes maximum revenue r[m][n] and the optimal first cut s[m][n]
// for each dimension m <= M and n <= N.
void Extended_Bottom_Up_Chocolate_Cutting(int M, int N, const vector<vector<int>>& p, vector<vector<int>>& r, vector<vector<Cut>>& s) {
    // Implicitly r[m][n] = 0 for m=0 or n=0 because our array is 0-initialized
    for (int m = 1; m <= M; m++) {
        for (int n = 1; n <= N; n++) {
            // Base case: selling it strictly as an m x n piece without any further cuts
            int max_val = p[m][n];
            Cut best_cut = {'N', 0}; // 'N' means we don't cut this piece

            // 1. Try all possible Horizontal cuts
            // Cutting an m x n piece into an i x n and an (m-i) x n piece
            for (int i = 1; i < m; i++) {
                if (max_val < r[i][n] + r[m - i][n]) {
                    max_val = r[i][n] + r[m - i][n];
                    best_cut = {'H', i};
                }
            }

            // 2. Try all possible Vertical cuts
            // Cutting an m x n piece into an m x j and an m x (n-j) piece
            for (int j = 1; j < n; j++) {
                if (max_val < r[m][j] + r[m][n - j]) {
                    max_val = r[m][j] + r[m][n - j];
                    best_cut = {'V', j};
                }
            }

            r[m][n] = max_val;
            s[m][n] = best_cut;
        }
    }
}

// PRINT-CUT-CHOCOLATE-SOLUTION(m, n, s)
// Recursively prints the sizes of the final decomposed chocolate blocks
void Print_Cut_Pieces(int m, int n, const vector<vector<Cut>>& s) {
    if (s[m][n].dir == 'N') {
        cout << m << "x" << n << " ";
    } else if (s[m][n].dir == 'H') {
        Print_Cut_Pieces(s[m][n].pos, n, s);
        Print_Cut_Pieces(m - s[m][n].pos, n, s);
    } else if (s[m][n].dir == 'V') {
        Print_Cut_Pieces(m, s[m][n].pos, s);
        Print_Cut_Pieces(m, n - s[m][n].pos, s);
    }
}

void Print_Cut_Chocolate_Solution(int M, int N, const vector<vector<int>>& p) {
    vector<vector<int>> r(M + 1, vector<int>(N + 1, 0));
    vector<vector<Cut>> s(M + 1, vector<Cut>(N + 1, {'N', 0}));

    Extended_Bottom_Up_Chocolate_Cutting(M, N, p, r, s);

    cout << "Maximum Revenue: " << r[M][N] << "\n";
    cout << "Optimal pieces (Rows x Cols): ";
    Print_Cut_Pieces(M, N, s);
    cout << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int M, N;
    // M refers to maximum rows (height), N to maximum columns (width)
    if (!(cin >> M >> N)) return 0;

    // p[m][n] is the price of an m x n solid block of chocolate
    // Initialize prices with 0
    vector<vector<int>> p(M + 1, vector<int>(N + 1, 0));
    for (int i = 1; i <= M; i++) {
        for (int j = 1; j <= N; j++) {
            cin >> p[i][j];
        }
    }

    Print_Cut_Chocolate_Solution(M, N, p);

    return 0;
}
