#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// ── Variant 1: Minimum Coins ──────────────────────────────────────────
int minCoins(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i && dp[i - coin] != INT_MAX) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

// Reconstruct which coins were used
vector<int> getCoinsUsed(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    vector<int> from(amount + 1, -1);  // tracks which coin was picked
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i && dp[i - coin] != INT_MAX) {
                if (dp[i - coin] + 1 < dp[i]) {
                    dp[i] = dp[i - coin] + 1;
                    from[i] = coin;
                }
            }
        }
    }

    vector<int> result;
    if (dp[amount] == INT_MAX) return result;  // not possible

    int cur = amount;
    while (cur > 0) {
        result.push_back(from[cur]);
        cur -= from[cur];
    }
    return result;
}

// ── Variant 2: Count Ways ─────────────────────────────────────────────
long long countWays(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;

    for (int coin : coins) {
        for (int i = coin; i <= amount; i++) {
            dp[i] += dp[i - coin];
        }
    }

    return dp[amount];
}

// ── Main ──────────────────────────────────────────────────────────────
int main() {
    vector<int> coins = {1, 5, 10, 25, 50};
    int amount;
        while(cin>> amount){

        // cout << "Coins: {1, 2, 5},  Amount: " << amount << "\n";
        // cout << "─────────────────────────────────\n";

        // // Variant 1
        // int minResult = minCoins(coins, amount);
        // if (minResult != -1) {
        //     cout << "Min coins needed : " << minResult << "\n";
        //     vector<int> used = getCoinsUsed(coins, amount);
        //     cout << "Coins used       : {";
        //     for (int i = 0; i < used.size(); i++) {
        //         cout << used[i];
        //         if (i + 1 < used.size()) cout << ", ";
        //     }
        //     cout << "}\n";
        // } else {
        //     cout << "Min coins: Not possible\n";
        // }

        // cout << "─────────────────────────────────\n";

        // Variant 2
        cout << countWays(coins, amount) << "\n";

    }

    return 0;
}