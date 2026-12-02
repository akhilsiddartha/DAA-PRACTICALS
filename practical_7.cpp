#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, amount;

    cout << "Enter number of coin denominations: ";
    cin >> n;

    vector<int> coins(n);

    // Input all coin denominations
    cout << "Enter coin denominations: ";
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    // Input total amount to be formed
    cout << "Enter total amount: ";
    cin >> amount;

    // Initialize DP array with maximum value
    vector<int> dp(amount + 1, amount + 1);
    dp[0] = 0;  // Zero coins are needed to make amount zero

    // Calculate minimum coins for each amount
    for (int i = 1; i <= amount; i++) {
        // Check every available coin
        for (int coin : coins) {
            if (coin <= i) {
                // Update minimum coin count
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    // Display minimum number of coins required
    cout << "Minimum coins = " << dp[amount] << endl;

    return 0;
}
