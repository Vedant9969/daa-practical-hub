// Assignment 9: Majority Element - Divide & Conquer vs Counting (Hash Map)
#include <iostream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <random>
#include <chrono>

using namespace std;
using namespace chrono;

int countInRange(const vector<int> &a, int val, int lo, int hi) {
    int c = 0;
    for (int i = lo; i <= hi; i++) {
        if (a[i] == val) c++;
    }
    return c;
}

// Returns {true, majority_element} or {false, -1} if none
pair<bool, int> majorityDC(const vector<int> &a, int lo, int hi) {
    if (lo > hi) return {false, -1};
    if (lo == hi) return {true, a[lo]};

    int mid = lo + (hi - lo) / 2;
    pair<bool, int> left = majorityDC(a, lo, mid);
    pair<bool, int> right = majorityDC(a, mid + 1, hi);

    if (left.first && right.first && left.second == right.second) return left;

    int len = hi - lo + 1;
    int lc = left.first  ? countInRange(a, left.second,  lo, hi) : 0;
    int rc = right.first ? countInRange(a, right.second, lo, hi) : 0;

    if (lc > len / 2) return left;
    if (rc > len / 2) return right;
    return {false, -1};
}

pair<bool, int> majorityCount(const vector<int> &a) {
    unordered_map<int, int> freq;
    int threshold = static_cast<int>(a.size()) / 2;
    for (int x : a) {
        if (++freq[x] > threshold) return {true, x};
    }
    return {false, -1};
}

int main() {
    int n;
    cout << "Enter n: ";
    if (!(cin >> n) || n < 0) {
        cout << "Invalid size.\n";
        return 1;
    }

    vector<int> a(n);
    if (n > 0) {
        cout << "Enter elements: ";
        for (int &x : a) cin >> x;
    }

    pair<bool, int> r1 = majorityDC(a, 0, n - 1);
    pair<bool, int> r2 = majorityCount(a);

    cout << "Divide & Conquer: " << (r1.first ? "majority = " + to_string(r1.second) : "no majority element") << "\n";
    cout << "Counting (hash) : " << (r2.first ? "majority = " + to_string(r2.second) : "no majority element") << "\n";

    // Performance comparison
    int N = 2000000;
    mt19937 rng(9);
    vector<int> big(N);
    for (int i = 0; i < N; i++) {
        big[i] = (rng() % 100 < 60) ? 7 : rng() % 1000;
    }

    auto t1 = high_resolution_clock::now();
    pair<bool, int> x = majorityDC(big, 0, N - 1);
    auto t2 = high_resolution_clock::now();
    pair<bool, int> y = majorityCount(big);
    auto t3 = high_resolution_clock::now();

    cout << "\nn = " << N << ": D&C -> " << (x.first ? to_string(x.second) : "none")
         << " in " << duration<double, milli>(t2 - t1).count() << " ms,  "
         << "Counting -> " << (y.first ? to_string(y.second) : "none")
         << " in " << duration<double, milli>(t3 - t2).count() << " ms\n";

    cout << "\nD&C     : T(n) = 2T(n/2) + O(n) => O(n log n) time, O(log n) space\n";
    cout << "Counting: O(n) time, O(n) space (hash map)\n";

    return 0;
}

// Enter n: 5
// Enter elements: 3
// 3
// 3
// 5
// 6
// Divide & Conquer: majority = 3
// Counting (hash) : majority = 3

// n = 2000000: D&C -> 7 in 89.2983 ms,  Counting -> 7 in 103.401 ms

// D&C     : T(n) = 2T(n/2) + O(n) => O(n log n) time, O(log n) space
// Counting: O(n) time, O(n) space (hash map)
