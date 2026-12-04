
#include <iostream>
using namespace std;

int partition(int a[], int low, int high, int choice) {
    int p;

    if (choice == 1)
        p = low;       // First element pivot
    else if (choice == 2)
        p = high;      // Last element pivot
    else {
        cout << "Enter pivot index (" << low << "-" << high << "): ";
        cin >> p;

        if (p < low || p > high) {
            cout << "Invalid pivot index!";
            exit(0);
        }
    }

    swap(a[p], a[high]);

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

void quickSort(int a[], int low, int high, int choice) {
    if (low < high) {
        int p = partition(a, low, high, choice);

        quickSort(a, low, p - 1, choice);
        quickSort(a, p + 1, high, choice);
    }
}

int main() {
    int n, a[100], b[100], choice;

    cout << "Enter array size: ";
    cin >> n;

    if (n < 1 || n > 100) {
        cout << "Invalid size!";
        return 0;
    }

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << "\n1. First Pivot";
    cout << "\n2. Last Pivot";
    cout << "\n3. User Selected Pivot";
    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid choice!";
        return 0;
    }

    for (int i = 0; i < n; i++)
        b[i] = a[i];

    quickSort(b, 0, n - 1, choice);

    cout << "\nSorted Array: ";
    for (int i = 0; i < n; i++)
        cout << b[i] << " ";

    cout << endl;

    return 0;
}
