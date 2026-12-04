
#include <iostream>
using namespace std;

long long comparisons = 0;

void merge(int a[], int low, int mid, int high) {
    int b[10000];
    int i = low, j = mid + 1, k = low;

    while (i <= mid && j <= high) {
        comparisons++;

        if (a[i] <= a[j])
            b[k++] = a[i++];
        else
            b[k++] = a[j++];
    }

    while (i <= mid)
        b[k++] = a[i++];

    while (j <= high)
        b[k++] = a[j++];

    for (int i = low; i <= high; i++)
        a[i] = b[i];
}

void mergeSort(int a[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;

        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);

        merge(a, low, mid, high);
    }
}

int main() {
    int n, a[10000];

    cout << "Enter array size: ";
    cin >> n;

    if (n < 1 || n > 10000) {
        cout << "Invalid size!";
        return 0;
    }

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    mergeSort(a, 0, n - 1);

    cout << "\nSorted Array: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\nNumber of Comparisons: " << comparisons;

    return 0;
}
