// Assignment 11: Selection problem - kth smallest (Divide & Conquer, Quickselect)
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;

mt19937 rng(2024);

// Returns kth smallest (1-based) in a[lo..hi]
int quickSelect(vector<int> &a, int lo, int hi, int k) {
    if (lo == hi) return a[lo];
    swap(a[lo + rng() % (hi - lo + 1)], a[hi]);   // random pivot
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++)
        if (a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[hi]);
    int p = i + 1, rank = p - lo + 1;
    if (k == rank) return a[p];
    if (k < rank) return quickSelect(a, lo, p - 1, k);
    return quickSelect(a, p + 1, hi, k - rank);
}

int main() {
    int n, k;
    cout << "Enter n: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements: ";
    for (int &x : a) cin >> x;
    cout << "Enter k (1.." << n << "): ";
    cin >> k;
    if (k < 1 || k > n) { cout << "Invalid k\n"; return 1; }

    vector<int> copy = a, check = a;
    int res = quickSelect(copy, 0, n - 1, k);
    sort(check.begin(), check.end());
    cout << "k = " << k << " -> smallest element = " << res << "\n";
    cout << "Verification by sorting     = " << check[k - 1] << "\n";
    cout << "\nQuickselect: Average O(n), Worst O(n^2) (O(n) worst-case with median of medians)\n";
    cout << "Space: O(log n) average recursion depth\n";
    return 0;
}

// Enter n: 5
// Enter elements: 33
// 55
// 78
// 33
// 23
// Enter k (1..5): 3
// k = 3 -> smallest element = 33
// Verification by sorting     = 33

// Quickselect: Average O(n), Worst O(n^2) (O(n) worst-case with median of medians)
// Space: O(log n) average recursion depth