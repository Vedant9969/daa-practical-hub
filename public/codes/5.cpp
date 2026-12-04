#include <iostream>
#include <vector>
using namespace std;

// The array must be sorted in increasing order.
int binarySearchIterative(const vector<int>& a, int key) {
    int low = 0, high = (int)a.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] == key) return mid;
        if (a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int binarySearchRecursive(const vector<int>& a, int low, int high, int key) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (a[mid] == key) return mid;
    if (a[mid] < key)
        return binarySearchRecursive(a, mid + 1, high, key);
    return binarySearchRecursive(a, low, mid - 1, key);
}

int main() {
    int n, key;
    cout << "Enter number of sorted elements: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements in sorted order: ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Enter value to search: ";
    cin >> key;

    int x = binarySearchIterative(a, key);
    int y = binarySearchRecursive(a, 0, n - 1, key);

    if (x != -1) cout << "Iterative: found at index " << x << "\n";
    else cout << "Iterative: not found\n";
    if (y != -1) cout << "Recursive: found at index " << y << "\n";
    else cout << "Recursive: not found\n";

    cout << "Both: O(log n) time. Iterative: O(1) extra space.\n";
    cout << "Recursive: O(log n) call-stack space.\n";
    return 0;
}