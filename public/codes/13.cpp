// Assignment 13: 0/1 Knapsack using DP - display selected items
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;

    vector<int> wt(n + 1), val(n + 1);
    cout << "Enter weights of " << n << " items: ";
    for (int i = 1; i <= n; i++) cin >> wt[i];

    cout << "Enter values of " << n << " items: ";
    for (int i = 1; i <= n; i++) cin >> val[i];

    cout << "Enter knapsack capacity: ";
    cin >> W;

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];
            if (wt[i] <= w) {
                dp[i][w] = max(dp[i][w], val[i] + dp[i - 1][w - wt[i]]);
            }
        }
    }

    cout << "\nMaximum value = " << dp[n][W] << "\n";

    // Backtrack to find selected items
    vector<int> chosen;
    int w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(i);
            w -= wt[i];
        }
    }
    reverse(chosen.begin(), chosen.end());

    int totalW = 0;
    cout << "Selected items (item, weight, value):\n";
    for (int i : chosen) {
        cout << "  Item " << i << ": w = " << wt[i] << ", v = " << val[i] << "\n";
        totalW += wt[i];
    }
    cout << "Total weight = " << totalW << " / " << W << "\n";
    cout << "\nTime: O(nW)   Space: O(nW)\n";
    return 0;
}

// Enter number of items: 4
// Enter weights of 4 items: 34
// 45
// 67
// 33
// Enter values of 4 items: 3
// 4
// 5
// 6
// Enter knapsack capacity: 50

// Maximum value = 6
// Selected items (item, weight, value):
//   Item 4: w = 33, v = 6
// Total weight = 33 / 50

// Time: O(nW)   Space: O(nW)
