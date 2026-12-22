#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
struct Student {
    string regId;       // RegID
    string name;        // Student Name
    double gpa;         // GPA
    int credits;        // Completed Credits
};
// ---- operation counters (global so that comesBefore() can update them) ----
long long cmpCount = 0;     // record comparisons
long long shiftCount = 0;   // records shifted one place to the right
long long insertCount = 0;  // key records written into a new position
// Returns true if record a must appear BEFORE record b in the report.
//   a before b  if  a.credits < b.credits
//               or  credits equal and a.gpa > b.gpa
bool comesBefore(const Student& a, const Student& b) {
    cmpCount++;
    if (a.credits != b.credits) return a.credits < b.credits;   // primary key  (ascending)
    return a.gpa > b.gpa;                                       // secondary key (descending GPA)
}
void printRecords(const Student a[], int n) {
    cout << "  " << left << setw(4) << "No." << setw(14) << "RegID" << setw(18) << "Name"
         << right << setw(6) << "GPA" << setw(10) << "Credits" << "\n";
    cout << "  " << string(52, '-') << "\n";
    for (int i = 0; i < n; i++)
        cout << "  " << left << setw(4) << i + 1 << setw(14) << a[i].regId << setw(18) << a[i].name
             << right << setw(6) << fixed << setprecision(2) << a[i].gpa << setw(10) << a[i].credits << "\n";
}
// compact "credits/gpa" view of the array used in the pass-by-pass trace
void printCompact(const Student a[], int n, int sortedUpTo) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << a[i].regId << "(" << a[i].credits << "/" << fixed << setprecision(1) << a[i].gpa << ")";
        if (i == sortedUpTo && sortedUpTo < n - 1) cout << " | ";
        else if (i < n - 1) cout << " ";
    }
    cout << "]";
} 
// Insertion sort: a[0..i-1] is always sorted; insert a[i] into it.
void insertionSort(Student a[], int n, bool trace) {
    for (int i = 1; i < n; i++) {
        Student key = a[i];                 // whole record is copied
        int j = i - 1;
        long long c0 = cmpCount, s0 = shiftCount;
        while (j >= 0 && comesBefore(key, a[j])) {   // key must go before a[j]
            a[j + 1] = a[j];                         // shift the complete record right
            shiftCount++;
            j--;
        }
        a[j + 1] = key;
        if (j + 1 != i) insertCount++;
        if (trace) {
            cout << "  Pass " << i << ": key=" << key.regId << "  comparisons=" << cmpCount - c0
                 << "  shifts=" << shiftCount - s0 << "\n          ";
            printCompact(a, n, i);
            cout << "\n";
        }
    }
}
bool isCorrectlySorted(const Student a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1].credits > a[i].credits) return false;
        if (a[i - 1].credits == a[i].credits && a[i - 1].gpa < a[i].gpa) return false;
    }
    return true;
}
void runTest(const string& title, Student data[], int n, bool trace) {
    cout << "\n================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "================================================================\n";
    if (n == 0) { cout << "  (no records) - nothing to sort\n"; return; }
    cout << "Records BEFORE sorting:\n"; printRecords(data, n);
    cmpCount = shiftCount = insertCount = 0;
    if (trace) { cout << "\nPass-by-pass trace  ( | separates sorted part from unsorted part ):\n  Start:  "; printCompact(data, n, 0); cout << "\n"; }
    insertionSort(data, n, trace);
    cout << "\nACADEMIC PROGRESS REPORT (ascending credits, ties: descending GPA):\n"; printRecords(data, n);
    cout << "\nComparisons        : " << cmpCount;
    cout << "\nRecord shifts      : " << shiftCount;
    cout << "\nRecord movements   : " << shiftCount + insertCount << "  (shifts + key placements that changed position)";
    cout << "\nOrder verified     : " << (isCorrectlySorted(data, n) ? "YES" : "NO") << "\n";
}
int main() {
    // ---- Test 1: small sample used in the Class Part trace ------------------
    Student t1[] = {{"R1","Aiman",3.2,30},{"R2","Bilal",3.6,33},{"R3","Chaudhry",3.9,30},
                    {"R4","Danish",2.8,36},{"R5","Esha",3.5,36},{"R6","Farhan",3.1,35}};
    runTest("Class Part sample (6 records, equal credits 30 and 36)", t1, 6, true);
    // ---- Test 2: mostly sorted list of 10 records (two late corrections) -----
    Student t2[] = {{"FA25-001","Ayesha Khan",3.80,12},{"FA25-002","Bilal Ahmed",3.10,15},
                    {"FA25-003","Hira Malik",3.55,18},{"FA25-004","Usman Tariq",2.90,24},
                    {"FA25-005","Sara Noor",3.95,21},{"FA25-006","Zain Ali",3.20,27},
                    {"FA25-007","Fatima Rauf",3.70,30},{"FA25-008","Omar Farooq",2.60,33},
                    {"FA25-009","Maryam Sheikh",3.40,25},{"FA25-010","Hamza Iqbal",3.05,39}};
    runTest("Mostly sorted (only FA25-005 and FA25-009 are out of place)", t2, 10, false);
    // ---- Test 3: equal credits, different GPA --------------------------------
    Student t3[] = {{"S-11","Kamran",2.75,45},{"S-12","Laiba",3.90,45},{"S-13","Moiz",3.30,45},
                    {"S-14","Nida",3.30,45},{"S-15","Owais",3.99,30},{"S-16","Pari",3.10,30}};
    runTest("Equal credits, different GPA (S-13 and S-14 tie on both keys: original order kept)", t3, 6, false);
    // ---- Test 4: already sorted (best case) ----------------------------------
    Student t4[] = {{"A1","One",3.0,10},{"A2","Two",3.0,20},{"A3","Three",3.0,30},{"A4","Four",3.0,40},{"A5","Five",3.0,50}};
    runTest("Already sorted (best case: n-1 comparisons, 0 shifts)", t4, 5, false);
    // ---- Test 5: reverse order (worst case) ----------------------------------
    Student t5[] = {{"B1","One",3.0,50},{"B2","Two",3.0,40},{"B3","Three",3.0,30},{"B4","Four",3.0,20},{"B5","Five",3.0,10}};
    runTest("Reverse order (worst case: n(n-1)/2 comparisons and shifts)", t5, 5, false);
    // ---- Test 6: edge cases -----------------------------------------------------
    Student t6[] = {{"E1","Only Student",3.5,66}};
    runTest("Single record", t6, 1, false);
    runTest("Empty list", t6, 0, false);
    return 0;
}