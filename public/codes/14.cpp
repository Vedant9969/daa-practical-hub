#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int knapsack(const vector<int> &wt, const vector<int> &val, int W, vector<int> &chosen) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];
            if (wt[i - 1] <= w) dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
        }
    chosen.clear();
    int w = W;
    for (int i = n; i >= 1; i--)
        if (dp[i][w] != dp[i - 1][w]) { chosen.push_back(i); w -= wt[i - 1]; }
    reverse(chosen.begin(), chosen.end());
    return dp[n][W];
}

struct TestCase {
    vector<int> wt, val;
    vector<int> capacities;
};

int main() {
    int numTests;
    cout << "Enter number of test cases: ";
    if (!(cin >> numTests)) return 0;

    vector<TestCase> tests(numTests);

    for (int t = 0; t < numTests; t++) {
        cout << "\n--- Input for Test case " << (t + 1) << " ---\n";
        
        int n;
        cout << "Enter number of items: ";
        cin >> n;
        tests[t].wt.resize(n);
        tests[t].val.resize(n);

        cout << "Enter weight and value for each item (w v):\n";
        for (int i = 0; i < n; i++) {
            cout << "Item " << (i + 1) << ": ";
            cin >> tests[t].wt[i] >> tests[t].val[i];
        }

        int numCaps;
        cout << "Enter number of capacities to test: ";
        cin >> numCaps;
        tests[t].capacities.resize(numCaps);

        cout << "Enter the capacities separated by spaces: ";
        for (int c = 0; c < numCaps; c++) {
            cin >> tests[t].capacities[c];
        }
    }

    cout << "\n================ RESULTS ================\n\n";

    int tc = 1;
    for (auto &t : tests) {
        cout << "=== Test case " << tc++ << " ===\nItems (w,v): ";
        for (size_t i = 0; i < t.wt.size(); i++) cout << "(" << t.wt[i] << "," << t.val[i] << ") ";
        cout << "\nCapacity\tMax value\tSelected items\n";
        for (int W : t.capacities) {
            vector<int> chosen;
            int best = knapsack(t.wt, t.val, W, chosen);
            cout << W << "\t\t" << best << "\t\t{ ";
            for (int i : chosen) cout << i << " ";
            cout << "}\n";
        }
        cout << "\n";
    }
    cout << "Observation: the maximum value is non-decreasing as capacity increases.\n";
    cout << "Time per case: O(nW)   Space: O(nW)\n";
    return 0;
}


// 2
// 4
// 1 1
// 3 4
// 4 5
// 5 7
// 4
// 4 7 10 13
// 3
// 10 60
// 20 100
// 30 120
// 3
// 30 50 60





// ================ RESULTS ================

// === Test case 1 ===
// Items (w,v): (1,1) (3,4) (4,5) (5,7) 
// Capacity	Max value	Selected items
// 4		5		{ 1 2 }
// 7		9		{ 2 3 }
// 10		13		{ 1 3 4 }
// 13		17		{ 1 2 3 4 }

// === Test case 2 ===
// Items (w,v): (10,60) (20,100) (30,120) 
// Capacity	Max value	Selected items
// 30		160		{ 1 2 }
// 50		220		{ 2 3 }
// 60		280		{ 1 2 3 }

// Observation: the maximum value is non-decreasing as capacity increases.
// Time per case: O(nW)   Space: O(nW)