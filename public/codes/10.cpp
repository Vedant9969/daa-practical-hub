// Assignment 10: Simultaneous max and min using Divide & Conquer
#include <iostream>
#include <vector>
using namespace std;

long long cmpCount;

void maxMin(const vector<int> &a, int lo, int hi, int &mx, int &mn) {
    if (lo == hi) { mx = mn = a[lo]; return; }
    if (hi == lo + 1) {                       // two elements: 1 comparison
        cmpCount++;
        if (a[lo] > a[hi]) { mx = a[lo]; mn = a[hi]; }
        else               { mx = a[hi]; mn = a[lo]; }
        return;
    }
    int mid = lo + (hi - lo) / 2, mx1, mn1, mx2, mn2;
    maxMin(a, lo, mid, mx1, mn1);
    maxMin(a, mid + 1, hi, mx2, mn2);
    cmpCount += 2;                            // one for max, one for min
    mx = max(mx1, mx2);
    mn = min(mn1, mn2);
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements: ";
    for (int &x : a) cin >> x;

    int mx, mn;
    cmpCount = 0;
    maxMin(a, 0, n - 1, mx, mn);
    cout << "Maximum = " << mx << "\nMinimum = " << mn << "\n";
    cout << "Comparisons (Divide & Conquer) = " << cmpCount << "\n";
    cout << "Comparisons (naive linear scan) = " << 2 * (n - 1) << "\n";
    cout << "Theoretical minimum = ceil(3n/2) - 2 = " << (3 * n + 1) / 2 - 2 << "\n";
    cout << "\nRecurrence: T(n) = 2T(n/2) + 2, T(2) = 1  =>  T(n) = 3n/2 - 2 (n power of 2)\n";
    return 0;
}
// Enter n: 5
// Enter elements: 33
// 45
// 67
// 24
// 68
// Maximum = 68
// Minimum = 24
// Comparisons (Divide & Conquer) = 6
// Comparisons (naive linear scan) = 8
// Theoretical minimum = ceil(3n/2) - 2 = 6

// Recurrence: T(n) = 2T(n/2) + 2, T(2) = 1  =>  T(n) = 3n/2 - 2 (n power of 2)