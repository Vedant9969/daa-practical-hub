#include <iostream>
#include <vector>
using namespace std;

// This version uses the last element as pivot.
int partitionArray(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low < high) {
        int p = partitionArray(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> a[i];

    quickSort(a, 0, n - 1);

    cout << "Sorted array: ";
    for (int x : a) cout << x << " ";
    cout << "\nBest/Average time: O(n log n)\n";
    cout << "Worst time: O(n^2), for example sorted input with this pivot choice.\n";
    cout << "Average recursion space: O(log n); worst: O(n).\n";
    return 0;
}