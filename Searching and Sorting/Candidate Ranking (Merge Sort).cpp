#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
struct Candidate {
    int id;             // Candidate ID
    string name;        // Candidate Name
    int experience;     // Experience in years (sorting key)
};
long long cmpCount = 0;
// Merge two sorted halves a[l..m] and a[m+1..r] into descending order.
// On a tie the LEFT element is taken first, so equal-experience candidates keep
// their original relative order (stability).
void mergeHalves(Candidate a[], Candidate tmp[], int l, int m, int r) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        cmpCount++;
        if (a[i].experience >= a[j].experience) tmp[k++] = a[i++];   // higher / equal experience first
        else                                    tmp[k++] = a[j++];
    }
    while (i <= m) tmp[k++] = a[i++];       // copy what is left of the left half
    while (j <= r) tmp[k++] = a[j++];       // copy what is left of the right half
    for (k = l; k <= r; k++) a[k] = tmp[k]; // copy back (whole records)
}
void mergeSort(Candidate a[], Candidate tmp[], int l, int r, bool trace, int depth) {
    if (l >= r) return;                     // base case: 0 or 1 element
    int m = l + (r - l) / 2;
    mergeSort(a, tmp, l, m, trace, depth + 1);
    mergeSort(a, tmp, m + 1, r, trace, depth + 1);
    mergeHalves(a, tmp, l, m, r);
    if (trace) {
        cout << string(depth * 2 + 2, ' ') << "merge [" << l << ".." << m << "] + [" << m + 1 << ".." << r << "] -> ";
        for (int i = l; i <= r; i++) cout << a[i].experience << (i < r ? " " : "");
        cout << "\n";
    }
}
void showList(const Candidate a[], int n, int limit) {
    cout << "  " << left << setw(6) << "Rank" << setw(8) << "ID" << setw(16) << "Name" << right << setw(12) << "Experience" << "\n";
    cout << "  " << string(42, '-') << "\n";
    for (int i = 0; i < n && i < limit; i++)
        cout << "  " << left << setw(6) << i + 1 << setw(8) << a[i].id << setw(16) << a[i].name << right << setw(8) << a[i].experience << " yrs\n";
    if (n > limit) cout << "  ... (" << n - limit << " more records)\n";
}
bool isDescending(const Candidate a[], int n) {
    for (int i = 1; i < n; i++) if (a[i - 1].experience < a[i].experience) return false;
    return true;
}
// stability: equal experience -> IDs stay in their original (ascending) order
bool isStable(const Candidate a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1].experience == a[i].experience && a[i - 1].id > a[i].id) return false;
    return true;
}
void runTest(const string& title, Candidate data[], int n, bool trace, int showLimit) {
    cout << "\n================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "================================================================\n";
    if (n == 0) { cout << "  (no candidates)\n"; return; }
    cout << "Records BEFORE sorting (first " << (n < showLimit ? n : showLimit) << "):\n";
    showList(data, n, showLimit);
    Candidate* tmp = new Candidate[n];
    cmpCount = 0;
    if (trace) cout << "\nMerge steps (experience values only):\n";
    mergeSort(data, tmp, 0, n - 1, trace, 0);
    delete[] tmp;
    cout << "\nRecords AFTER sorting (descending experience):\n";
    showList(data, n, showLimit);
    cout << "\nMost experienced candidate (interview first): " << data[0].name << " (ID " << data[0].id
         << ", " << data[0].experience << " years)\n";
    cout << "Comparisons made : " << cmpCount << "\n";
    cout << "Descending order : " << (isDescending(data, n) ? "verified" : "FAILED") << "\n";
    cout << "Stable for ties  : " << (isStable(data, n) ? "verified" : "FAILED") << "\n";
}
int main() {
    // ---- Test 1: small sample (traced in the Class Part) --------------------
    Candidate t1[] = {{5001,"Ali Raza",4},{5002,"Bushra Anwar",9},{5003,"Chand Mehmood",2},{5004,"Dua Fatima",9},
                      {5005,"Ehsan Elahi",6},{5006,"Faiza Latif",1},{5007,"Ghulam Nabi",12},{5008,"Hina Saleem",6}};
    runTest("Sample of 8 candidates with traced merging", t1, 8, true, 8);
    // ---- Test 2: the real size - 100 candidates (experience 0..20, many ties) ----
    Candidate* big = new Candidate[100];
    unsigned long long seed = 12345;
    for (int i = 0; i < 100; i++) {
        seed = (seed * 1103515245ULL + 12345ULL) % 2147483648ULL;      // simple deterministic generator
        big[i].id = 5001 + i;
        big[i].name = "Candidate_" + to_string(i + 1);
        big[i].experience = (int)((seed >> 8) % 21);
    }
    runTest("100 shortlisted candidates", big, 100, false, 10);
    delete[] big;
    // ---- Edge cases ----------------------------------------------------------------
    Candidate same[] = {{1,"A",5},{2,"B",5},{3,"C",5},{4,"D",5}};
    runTest("All candidates have equal experience (order must not change)", same, 4, false, 4);
    Candidate desc[] = {{1,"A",9},{2,"B",7},{3,"C",4},{4,"D",1}};
    runTest("Already in descending order", desc, 4, false, 4);
    Candidate one[] = {{1,"Solo",3}};
    runTest("Single candidate", one, 1, false, 1);
    runTest("Empty list", one, 0, false, 1);
    return 0;
}