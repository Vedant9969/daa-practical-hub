// Assignment 12: Fibonacci - Recursion vs Dynamic Programming
#include <iostream>
#include <iomanip>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

long long fibRec(int n) {                             // O(2^n) time, O(n) stack
    if (n <= 1) return n;
    return fibRec(n - 1) + fibRec(n - 2);
}

long long fibMemo(int n, vector<long long> &memo) {   // Top-down DP: O(n) time, O(n) space
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

long long fibTab(int n) {                             // Bottom-up DP: O(n) time, O(n) space
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0; 
    dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

long long fibOpt(int n) {                             // Space-optimised DP: O(n) time, O(1) space
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    int n;
    cout << "Enter n (0 to 92; recursion gets very slow above ~42): ";
    if (!(cin >> n) || n < 0 || n > 92) {
        cout << "Invalid input. Please enter n between 0 and 92.\n";
        return 1;
    }

    auto t0 = high_resolution_clock::now();
    long long r1 = (n <= 45) ? fibRec(n) : -1;
    auto t1 = high_resolution_clock::now();

    vector<long long> memo(n + 1, -1);
    auto t1_memo = high_resolution_clock::now();
    long long r2 = fibMemo(n, memo);
    auto t2 = high_resolution_clock::now();

    long long r3 = fibTab(n);
    auto t3 = high_resolution_clock::now();

    long long r4 = fibOpt(n);
    auto t4 = high_resolution_clock::now();

    auto us = [](high_resolution_clock::time_point a, high_resolution_clock::time_point b) {
        return duration<double, micro>(b - a).count();
    };

    cout << "\n" << left
         << setw(22) << "Method"
         << setw(22) << "Result"
         << setw(14) << "Time(us)"
         << setw(10) << "Time"
         << "Space\n";
    cout << string(75, '-') << "\n";

    cout << fixed << setprecision(3);

    if (r1 != -1) {
        cout << setw(22) << "Recursion"
             << setw(22) << r1
             << setw(14) << us(t0, t1)
             << setw(10) << "O(2^n)"
             << "O(n)\n";
    } else {
        cout << setw(22) << "Recursion"
             << setw(22) << "skipped (n > 45)"
             << setw(14) << "-"
             << setw(10) << "O(2^n)"
             << "O(n)\n";
    }

    cout << setw(22) << "DP memoization"
         << setw(22) << r2
         << setw(14) << us(t1_memo, t2)
         << setw(10) << "O(n)"
         << "O(n)\n";

    cout << setw(22) << "DP tabulation"
         << setw(22) << r3
         << setw(14) << us(t2, t3)
         << setw(10) << "O(n)"
         << "O(n)\n";

    cout << setw(22) << "DP space-optimised"
         << setw(22) << r4
         << setw(14) << us(t3, t4)
         << setw(10) << "O(n)"
         << "O(1)\n";

    return 0;
}