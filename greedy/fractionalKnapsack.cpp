#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent an item in the knapsack
struct Item {
    int id;       // Item identifier
    int value;    // v_i
    int weight;   // w_i
};

// Comparator function to sort items based on value-to-weight ratio in descending order
bool compareItems(const Item& a, const Item& b) {
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2;
}

// FRACTIONAL-KNAPSACK(v, w, W)
// As described in CLRS: takes value arrays, weight arrays, and maximum knapsack capacity W.
double fractionalKnapsack(int W, vector<Item>& items) {
    // 1. Compute value per pound for each item
    // 2. Sort items by value per pound in monotonically decreasing order
    sort(items.begin(), items.end(), compareItems);

    double totalValue = 0.0;
    int currentWeight = 0;

    for (int i = 0; i < items.size(); i++) {
        // If adding the entire item won't overflow the capacity
        if (currentWeight + items[i].weight <= W) {
            currentWeight += items[i].weight;
            totalValue += items[i].value;
            cout << "Took all of item " << items[i].id 
                 << " (weight: " << items[i].weight << ", value: " << items[i].value << ")\n";
        } 
        // If we can only take a fraction of the remaining item
        else {
            int remainingWeight = W - currentWeight;
            double fraction = (double)remainingWeight / items[i].weight;
            totalValue += items[i].value * fraction;
            cout << "Took " << fraction * 100 << "% of item " << items[i].id 
                 << " (weight taken: " << remainingWeight << ", added value: " << items[i].value * fraction << ")\n";
            // The knapsack is now full
            break; 
        }
    }

    return totalValue;
}

int main() {
    // Fast I/O for Competitive Programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, W;
    cin >> n >> W;

    vector<Item> items(n);
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        cin >> items[i].value >> items[i].weight;
    }

    cout << "Maximum value in Fractional Knapsack = " << fractionalKnapsack(W, items) << "\n";

    return 0;
}
