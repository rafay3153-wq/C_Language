#include <iostream>
#include <string>
using namespace std;
long long comparisons = 0, swaps = 0, partitions = 0;
void printArray(const int a[], int n, int pivotIndex = -1) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i == pivotIndex) cout << "<" << a[i] << ">";    // final position of the pivot
        else cout << a[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]";
}
 
void swapInts(int& x, int& y) { int t = x; x = y; y = t; } 
// Lomuto partition of a[low..high]; returns the final index of the pivot.
int partition(int a[], int low, int high) {
    int pivot = a[high];                    // last element is the pivot
    int i = low - 1;                        // boundary of the "<= pivot" region
    for (int j = low; j < high; j++) {
        comparisons++;                      // compare a[j] with the pivot
        if (a[j] <= pivot) {
            i++;
            if (i != j) { swapInts(a[i], a[j]); swaps++; }   // only real swaps are counted
        }
    }
    if (i + 1 != high) { swapInts(a[i + 1], a[high]); swaps++; }   // put pivot in its final place
    return i + 1;
}
 
int N_GLOBAL = 0;
// text for a sub-array a[lo..hi]
string describe(int lo, int hi) {
    if (hi < lo)  return "[empty]";
    if (hi == lo) return "[" + to_string(lo) + "] (size 1, done)";
    return "[" + to_string(lo) + ".." + to_string(hi) + "]";
}   // only used so that the trace can print the whole array 
void quickSort(int a[], int low, int high) {
    if (low >= high) return;                // sub-array of size 0 or 1 is already sorted
    int pivotValue = a[high];
    long long c0 = comparisons, s0 = swaps;
    int p = partition(a, low, high);
    partitions++;
    cout << "Partition " << partitions << ": low=" << low << " high=" << high << " pivot=" << pivotValue
         << " -> final index " << p << "  (comparisons " << comparisons - c0 << ", swaps " << swaps - s0 << ")\n";
    cout << "   array: "; printArray(a, N_GLOBAL, p); cout << "\n";
    cout << "   left sub-array  " << describe(low, p - 1) << "   right sub-array " << describe(p + 1, high) << "\n";
    quickSort(a, low, p - 1);
    quickSort(a, p + 1, high);
}
void runTest(const string& title, int a[], int n) {
    cout << "\n================================================================\n";
    cout << "TEST: " << title << "\n================================================================\n";
    comparisons = swaps = partitions = 0;
    N_GLOBAL = n;
    cout << "Original array: "; printArray(a, n); cout << "\n\n";
    quickSort(a, 0, n - 1);
    cout << "\nSorted array  : "; printArray(a, n); cout << "\n";
    cout << "Partitions: " << partitions << "   Comparisons: " << comparisons << "   Swaps: " << swaps << "\n";
}
int main() {
    int prices[] = {72, 35, 90, 18, 60, 42, 85, 27, 55, 40};
    runTest("Given product prices", prices, 10);
    int sorted[] = {10, 20, 30, 40, 50, 60};
    runTest("Already sorted (worst case for last-element pivot)", sorted, 6);
    int reversed[] = {60, 50, 40, 30, 20, 10};
    runTest("Reverse sorted", reversed, 6);
    int dup[] = {40, 20, 40, 10, 20, 40, 30};
    runTest("Duplicate values", dup, 7);
    int one[] = {5};
    runTest("Single element", one, 1);
    return 0;
}