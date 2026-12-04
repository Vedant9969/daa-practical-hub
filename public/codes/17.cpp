// Assignment 17: Fractional Knapsack (Greedy) and comparison with 0/1 Knapsack
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item
{
    int id, w, v;
    double ratio;
};

int main()
{
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    vector<Item> it(n);
    cout << "Enter weight and value of each item:\n";
    for (int i = 0; i < n; i++)
    {
        it[i].id = i + 1;
        cin >> it[i].w >> it[i].v;
        it[i].ratio = (double)it[i].v / it[i].w;
    }
    cout << "Enter capacity: ";
    cin >> W;

    // Greedy: sort by value/weight descending
    vector<Item> s = it;
    sort(s.begin(), s.end(), [](const Item &a, const Item &b)
         { return a.ratio > b.ratio; });

    double total = 0, remain = W;
    cout << fixed << setprecision(2) << "\nFractional Knapsack (Greedy):\n";
    for (auto &x : s)
    {
        if (remain <= 0)
            break;
        if (x.w <= remain)
        {
            cout << "  Item " << x.id << ": take 100%  (w=" << x.w << ", v=" << x.v << ")\n";
            total += x.v;
            remain -= x.w;
        }
        else
        {
            double frac = remain / x.w;
            cout << "  Item " << x.id << ": take " << frac * 100 << "%  -> value " << frac * x.v << "\n";
            total += frac * x.v;
            remain = 0;
        }
    }
    cout << "Maximum value (fractional) = " << total << "\n";

    // 0/1 knapsack with DP for comparison
    vector<int> dp(W + 1, 0);
    for (auto &x : it)
        for (int w = W; w >= x.w; w--)
            dp[w] = max(dp[w], dp[w - x.w] + x.v);
    cout << "Maximum value (0/1 DP)     = " << dp[W] << "\n";

    cout << "\nFractional >= 0/1 always, since fractional allows splitting items.\n";
    cout << "Greedy: O(n log n) time, optimal for fractional.  0/1 needs DP: O(nW).\n";
    return 0;
}

/*
Input format: Number of items, weight and value of each item, then capacity.
Sample input:
3
10 60
20 100
30 120
50
*/
