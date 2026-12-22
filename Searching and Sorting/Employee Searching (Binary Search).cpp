#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
struct Employee {
    int id;
    string name;
    string department;
};
// Binary search. Returns the index of the employee or -1.
// 'comparisons' counts one three-way comparison of the target with a[mid] per iteration.
int binarySearch(const Employee a[], int n, int target, int& comparisons, bool showSteps) {
    int low = 0, high = n - 1;
    comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;       // avoids overflow of (low+high)
        comparisons++;
        if (showSteps)
            cout << "    step " << comparisons << ": low=" << low << " high=" << high << " mid=" << mid
                 << " id[mid]=" << a[mid].id << "  ";
        if (a[mid].id == target) {
            if (showSteps) cout << "== target -> FOUND\n";
            return mid;
        } else if (a[mid].id < target) {
            if (showSteps) cout << "< target -> search right half\n";
            low = mid + 1;
        } else {
            if (showSteps) cout << "> target -> search left half\n";
            high = mid - 1;
        }
    }
    return -1;                                  // search space became empty
}
void searchAndReport(const Employee a[], int n, int target, const string& label) {
    int cmp;
    cout << "\nSearch for ID " << target << "  (" << label << ")\n";
    int idx = binarySearch(a, n, target, cmp, true);
    if (idx >= 0)
        cout << "  RESULT: FOUND at index " << idx << " -> ID " << a[idx].id << ", Name: " << a[idx].name
             << ", Department: " << a[idx].department << "\n";
    else
        cout << "  RESULT: Employee ID " << target << " does not exist in the records.\n";
    cout << "  Comparisons performed: " << cmp << "\n";
}
int main() {
    const int N = 100;
    const string depts[] = {"Finance", "Marketing", "Engineering", "HR", "Operations"};
    Employee* emp = new Employee[N];
    for (int i = 0; i < N; i++) {               // IDs 2001, 2004, 2007, ... 2298 (ascending, step 3)
        emp[i].id = 2001 + 3 * i;
        emp[i].name = "Employee_" + to_string(i + 1);
        emp[i].department = depts[i % 5];
    }
    cout << "100 employee records, IDs " << emp[0].id << " to " << emp[N - 1].id << " (ascending, step 3)\n";
    cout << "Maximum comparisons for N = 100 is floor(log2(100)) + 1 = 7\n";
    searchAndReport(emp, N, 2004, "near the beginning (index 1)");
    searchAndReport(emp, N, 2151, "near the middle (index 50)");
    searchAndReport(emp, N, 2295, "near the end (index 98)");
    searchAndReport(emp, N, 2152, "NON-EXISTING, lies between two IDs");
    // ---- extra edge cases ------------------------------------------------------
    searchAndReport(emp, N, 2001, "first record");
    searchAndReport(emp, N, 2298, "last record");
    searchAndReport(emp, N, 1500, "smaller than every ID");
    searchAndReport(emp, N, 3000, "larger than every ID");
    // worst-case check over every stored ID and a few missing ones
    int worst = 0, cmp;
    for (int i = 0; i < N; i++) { binarySearch(emp, N, emp[i].id, cmp, false); if (cmp > worst) worst = cmp; }
    for (int id = 1990; id < 2310; id++) { binarySearch(emp, N, id, cmp, false); if (cmp > worst) worst = cmp; }
    cout << "\nLargest number of comparisons seen over all successful and unsuccessful searches: " << worst << " (bound = 7)\n";
    // single-element and empty lists
    Employee one[1] = {{42, "Solo", "HR"}};
    searchAndReport(one, 1, 42, "single-record list, present");
    searchAndReport(one, 1, 7, "single-record list, absent");
    int c; cout << "\nEmpty list: result index = " << binarySearch(one, 0, 42, c, false) << " after " << c << " comparisons\n";
    delete[] emp;
    return 0;
}