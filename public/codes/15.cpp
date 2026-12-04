// Assignment 15: Travelling Salesman Problem - DP (Held-Karp), minimum-cost tour
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    cout << "Enter number of cities: ";
    cin >> n;
    vector<vector<int>> d(n, vector<int>(n));
    cout << "Enter cost matrix (" << n << "x" << n << "):\n";
    for (auto &r : d) for (int &x : r) cin >> x;

    const int INF = INT_MAX / 2;
    int FULL = 1 << n;
    // dp[mask][i] = min cost to start at 0, visit cities in mask, and end at i
    vector<vector<int>> dp(FULL, vector<int>(n, INF)), parent(FULL, vector<int>(n, -1));
    dp[1][0] = 0;

    for (int mask = 1; mask < FULL; mask++) {
        if (!(mask & 1)) continue;
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] >= INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue;
                int nm = mask | (1 << j);
                if (dp[mask][i] + d[i][j] < dp[nm][j]) {
                    dp[nm][j] = dp[mask][i] + d[i][j];
                    parent[nm][j] = i;
                }
            }
        }
    }

    int best = INF, last = -1;
    for (int i = 1; i < n; i++)
        if (dp[FULL - 1][i] + d[i][0] < best) { best = dp[FULL - 1][i] + d[i][0]; last = i; }

    if (n == 1) { cout << "Minimum cost = 0\n"; return 0; }

    vector<int> path;
    int mask = FULL - 1, cur = last;
    while (cur != -1) { path.push_back(cur); int p = parent[mask][cur]; mask ^= (1 << cur); cur = p; }

    cout << "\nMinimum tour cost = " << best << "\nTour: ";
    for (int i = (int)path.size() - 1; i >= 0; i--) cout << path[i] << " -> ";
    cout << "0\n";
    cout << "\nTime: O(n^2 * 2^n)   Space: O(n * 2^n)\n";
    return 0;
}


// Enter number of cities: 4
// Enter cost matrix (4x4):
// 22
// 44
// 56
// 34
// 23
// 56
// 67
// 23
// 67
// 88
// 98
// 34
// 85
// 33
// 23
// 67

// Minimum tour cost = 146
// Tour: 0 -> 2 -> 3 -> 1 -> 0

// Time: O(n^2 * 2^n)   Space: O(n * 2^n)
