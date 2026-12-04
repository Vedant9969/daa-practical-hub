// Assignment 22: N-Queens using Backtracking - display all solutions
#include <iostream>
#include <vector>
using namespace std;

int n, solutions = 0;
vector<int> col;                    // col[row] = column of queen in that row
vector<bool> usedCol, diag1, diag2; // column, (row-col) diagonal, (row+col) diagonal

void printBoard()
{
    cout << "Solution " << solutions << ":\n";
    for (int r = 0; r < n; r++)
    {
        for (int c = 0; c < n; c++)
            cout << (col[r] == c ? "Q " : ". ");
        cout << "\n";
    }
    cout << "\n";
}

void solve(int row)
{
    if (row == n)
    {
        solutions++;
        printBoard();
        return;
    }
    for (int c = 0; c < n; c++)
    {
        if (usedCol[c] || diag1[row - c + n - 1] || diag2[row + c])
            continue; // not safe
        col[row] = c;
        usedCol[c] = diag1[row - c + n - 1] = diag2[row + c] = true; // place
        solve(row + 1);
        usedCol[c] = diag1[row - c + n - 1] = diag2[row + c] = false; // backtrack
    }
}

int main()
{
    cout << "Enter N: ";
    cin >> n;
    col.assign(n, -1);
    usedCol.assign(n, false);
    diag1.assign(2 * n, false);
    diag2.assign(2 * n, false);
    solve(0);
    cout << "Total solutions for N = " << n << ": " << solutions << "\n";
    cout << "(Known counts: N=4 -> 2, N=5 -> 10, N=6 -> 4, N=8 -> 92)\n";
    cout << "\nTime: O(N!) worst case, heavily pruned   Space: O(N)\n";
    return 0;
}

/*
Input format: Board size N.
Sample input:
4
*/
