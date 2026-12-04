#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cout << "Enter number of cities: ";
    cin >> n;
    vector<vector<int>> d(n, vector<int>(n));
    cout << "Enter distance matrix:\n";
    for (auto &r : d)
        for (int &x : r)
            cin >> x;
    int F = 1 << n, INF = 1e9;
    vector<vector<int>> dp(F, vector<int>(n, INF));
    dp[1][0] = 0;
    for (int m = 1; m < F; m++)
        for (int i = 0; i < n; i++)
            if (dp[m][i] != INF)
                for (int j = 0; j < n; j++)
                    if (!(m & (1 << j)))
                        dp[m | (1 << j)][j] = min(dp[m | (1 << j)][j], dp[m][i] + d[i][j]);
    int best = INF;
    for (int i = 0; i < n; i++)
        best = min(best, dp[F - 1][i] + d[i][0]);
    vector<int> p;
    for (int i = 1; i < n; i++)
        p.push_back(i);
    int brute = INF;
    do
    {
        int cost = 0, u = 0;
        for (int v : p)
        {
            cost += d[u][v];
            u = v;
        }
        brute = min(brute, cost + d[u][0]);
    } while (next_permutation(p.begin(), p.end()));
    cout << "DP: " << best << "\nBrute: " << brute << "\nDP time: O(n^2 * 2^n), space: O(n * 2^n)\nBrute time: O(n!), auxiliary space: O(n)\n";
}

/*
Input format: Number of cities, then n x n distance matrix.

Sample input:
4
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0

Expected output (key results):
DP: 80
Brute: 80
*/
