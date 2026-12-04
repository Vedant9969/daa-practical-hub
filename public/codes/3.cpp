#include <iostream>
using namespace std;

unsigned long long factorialIterative(int n) {
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

unsigned long long factorialRecursive(int n) {
    if (n <= 1) return 1;       // Base case
    return n * factorialRecursive(n - 1);
}

int main() {
    int n;
    cout << "Enter a non-negative number (0 to 20): ";
    cin >> n;

    if (n < 0 || n > 20) {
        cout << "Please enter a number from 0 to 20.\n";
        return 0;
    }

    cout << "Iterative factorial = " << factorialIterative(n) << "\n";
    cout << "Recursive factorial = " << factorialRecursive(n) << "\n";
    cout << "Iterative: O(n) time, O(1) extra space\n";
    cout << "Recursive: O(n) time, O(n) call-stack space\n";
    return 0;
}