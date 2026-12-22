#include <iostream>
using namespace std;
long long comparisons = 0, shifts = 0;
void printArray(const int a[], int n, int firstSorted) {
    // firstSorted = index where the sorted portion (right side) starts
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i == firstSorted && firstSorted > 0) cout << " |";
        cout << (i == 0 ? "" : " ") << a[i];
    }
    cout << "]";
}
// a[i+1 .. n-1] is the sorted part (descending). Insert a[i] into it.
void insertionSortRightToLeft(int a[], int n) {
    cout << "Initial array : "; printArray(a, n, n - 1); cout << "   (sorted part = last element only)\n\n";
    for (int i = n - 2; i >= 0; i--) {
        int key = a[i];                         // element to insert
        int j = i + 1;                          // first element of the sorted part
        long long c0 = comparisons, s0 = shifts;
        // elements GREATER than key must stay to the left of it, so they shift one place left
        while (j < n) {
            comparisons++;
            if (a[j] > key) { a[j - 1] = a[j]; shifts++; j++; }
            else break;
        }
        a[j - 1] = key;                         // insert key in the gap
        cout << "Pass " << (n - 1 - i) << ": key = " << key << "  comparisons = " << comparisons - c0
             << "  shifts = " << shifts - s0 << "  inserted at index " << j - 1 << "\n";
        cout << "        array : "; printArray(a, n, i); cout << "\n";
    }
} 
void runTest(const string& title, int a[], int n) {
    cout << "\n================================================================\n";
    cout << "TEST: " << title << "\n================================================================\n";
    comparisons = shifts = 0;
    if (n == 0) { cout << "empty array - nothing to sort\n"; return; }
    insertionSortRightToLeft(a, n);
    cout << "\nFinal sorted array (descending): ";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ", " : "\n");
    cout << "Total element comparisons: " << comparisons << "\n";
    cout << "Total element shifts     : " << shifts << "\n";
}
int main() {
    int marks[] = {78, 45, 90, 62, 55, 88, 33, 70};
    runTest("Given quiz marks", marks, 8);
    int sorted[] = {95, 80, 60, 40, 20};       // already descending (best case)
    runTest("Already in descending order (best case)", sorted, 5);
    int ascending[] = {10, 20, 30, 40, 50};    // ascending (worst case for this sort)
    runTest("Ascending input (worst case)", ascending, 5);
    int dup[] = {50, 70, 50, 90, 70};          // repeated marks
    runTest("Repeated marks", dup, 5);
    int one[] = {64};
    runTest("Single mark", one, 1);
    runTest("Empty array", one, 0);
    return 0;
}