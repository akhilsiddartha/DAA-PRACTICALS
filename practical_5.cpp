#include <iostream>
using namespace std;

int main() {
    int n, W;

    cout << "Enter number of items: ";
    cin >> n;

    int weight[n], value[n];

    // Input weights of all items
    cout << "Enter weights: ";
    for (int i = 0; i < n; i++)
        cin >> weight[i];

    // Input values of all items
    cout << "Enter values: ";
    for (int i = 0; i < n; i++)
        cin >> value[i];

    // Input maximum capacity of knapsack
    cout << "Enter capacity: ";
    cin >> W;

    // Create DP table to store maximum profit
    int dp[n + 1][W + 1];

    // Knapsack DP
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {

            // If no items or capacity is zero, profit is zero
            if (i == 0 || w == 0)
                dp[i][w] = 0;

            // Check whether the current item can be included
            else if (weight[i - 1] <= w)
                dp[i][w] = max(
                    // Maximum profit by including or excluding the item
                    value[i - 1] + dp[i - 1][w - weight[i - 1]],
                    dp[i - 1][w]
                );

            // If item weight exceeds capacity, exclude the item
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // Maximum profit
    cout << "\nMaximum Profit = " << dp[n][W] << endl;

    // Find selected items
    cout << "Selected Items: ";

    int w = W;  // Start from maximum capacity

    // Trace back through the DP table to find selected items
    for (int i = n; i > 0; i--) {
        // If values are different, the current item is selected
        if (dp[i][w] != dp[i - 1][w]) {
            cout << "Item " << i << " ";
            w = w - weight[i - 1];  // Reduce remaining capacity
        }
    }

    // Display selected weights/denominations
    cout << "\nSelected Weights: ";

    w = W;  // Reset capacity for weight calculation

    // Find and display weights of selected items
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            cout << weight[i - 1] << " ";
            w = w - weight[i - 1];  // Update remaining capacity
        }
    }

    cout << endl;

    return 0;
}
