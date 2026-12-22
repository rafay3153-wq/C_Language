#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;
struct Transaction {
    int transactionID;
    string productName;
    double amount;
    string timestamp;       // "HH:MM:SS" - fixed width, so string comparison = time comparison
};
long long cmpCount = 0;
// Returns true if a must appear BEFORE b.
bool precedes(const Transaction& a, const Transaction& b) {
    cmpCount++;                                    // one record comparison
    if (a.amount != b.amount) return a.amount > b.amount;   // higher amount first
    return a.timestamp < b.timestamp;                       // equal amount: earlier time first
}
// Merge a[l..m] and a[m+1..r]. The right element is taken only when it strictly
// precedes the left one, so records that compare equal keep their input order (stable).
void mergeHalves(Transaction a[], Transaction tmp[], int l, int m, int r) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (precedes(a[j], a[i])) tmp[k++] = a[j++];
        else                      tmp[k++] = a[i++];
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (k = l; k <= r; k++) a[k] = tmp[k];        // whole records are copied
}
void mergeSort(Transaction a[], Transaction tmp[], int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, tmp, l, m);
    mergeSort(a, tmp, m + 1, r);
    mergeHalves(a, tmp, l, m, r);
}
void show(const Transaction a[], int n, int limit) {
    cout << "  " << left << setw(6) << "TxID" << setw(18) << "Product" << right << setw(10) << "Amount" << "   " << left << "Timestamp" << "\n";
    cout << "  " << string(46, '-') << "\n";
    for (int i = 0; i < n && i < limit; i++)
        cout << "  " << left << setw(6) << a[i].transactionID << setw(18) << a[i].productName << right << setw(10)
             << fixed << setprecision(2) << a[i].amount << "   " << left << a[i].timestamp << "\n";
    if (n > limit) cout << "  ... (" << n - limit << " more)\n";
}
bool isCorrectlyOrdered(const Transaction a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1].amount < a[i].amount) return false;
        if (a[i - 1].amount == a[i].amount && a[i - 1].timestamp > a[i].timestamp) return false;
    }
    return true;
}
void runTest(const string& title, Transaction data[], int n, int showLimit) {
    cout << "\n================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "================================================================\n";
    if (n == 0) { cout << "  (no transactions)\n"; return; }
    cout << "BEFORE sorting (first " << (n < showLimit ? n : showLimit) << " records):\n"; show(data, n, showLimit);
    Transaction* tmp = new Transaction[n];
    cmpCount = 0;
    mergeSort(data, tmp, 0, n - 1);
    delete[] tmp;
    cout << "\nAFTER sorting (descending amount, ties by ascending timestamp):\n"; show(data, n, showLimit);
    if (n > showLimit) { cout << "  ... last 3 records:\n"; show(data + n - 3, 3, 3); }
    cout << "\nRecord comparisons : " << cmpCount;
    cout << "\nOrder verified     : " << (isCorrectlyOrdered(data, n) ? "YES (both keys)" : "NO") << "\n";
} 
string clock(long secs) {                           // seconds since midnight -> "HH:MM:SS"
    char buf[48];
    snprintf(buf, sizeof buf, "%02ld:%02ld:%02ld", secs / 3600, (secs / 60) % 60, secs % 60);
    return string(buf);
}
int main() {
    // ---- Test 1: mostly chronological sample with repeated amounts -----------------
    Transaction t1[] = {
        {1001,"Laptop",1500.00,"09:05:12"},{1002,"Mouse",25.50,"09:07:40"},{1003,"Keyboard",75.00,"09:15:03"},
        {1004,"Monitor",320.00,"09:22:18"},{1005,"Mouse",25.50,"09:30:55"},{1006,"Phone",899.99,"09:41:09"},
        {1007,"Laptop",1500.00,"09:55:31"},{1008,"Cable",9.99,"10:02:47"},{1009,"Headset",75.00,"10:11:26"},
        {1010,"Refund-Printer",-120.00,"10:20:14"},{1011,"Phone (discount)",799.99,"10:35:50"},{1012,"Monitor",320.00,"10:48:02"}};
    runTest("Mostly chronological sample: different amounts + repeated amounts", t1, 12, 12);
    // ---- Test 2: equal amounts with timestamps out of order (secondary key) ---------
    Transaction t2[] = {
        {2001,"Adjustment A",100.00,"12:30:00"},{2002,"Adjustment B",100.00,"11:59:59"},
        {2003,"Adjustment C",100.00,"12:00:05"},{2004,"Sale",250.00,"13:10:10"},
        {2005,"Adjustment D",100.00,"08:15:45"},{2006,"Sale",250.00,"07:45:00"}};
    runTest("Equal amounts, timestamps NOT in order", t2, 6, 6);
    // ---- Test 3: all amounts equal / already in required order ------------------------
    Transaction t3[] = {{3001,"A",50.0,"10:00:00"},{3002,"B",50.0,"10:00:01"},{3003,"C",50.0,"10:00:02"}};
    runTest("All amounts equal and already chronological", t3, 3, 3);
    // ---- Test 4: 50,000 transactions of one day (mostly chronological) -------------------
    const int N = 50000;
    Transaction* big = new Transaction[N];
    unsigned long long seed = 2026;
    for (int i = 0; i < N; i++) {
        seed = (seed * 1103515245ULL + 12345ULL) % 2147483648ULL;
        big[i].transactionID = 100000 + i;
        big[i].productName = "Item_" + to_string((seed >> 4) % 500);
        big[i].amount = (double)((seed >> 9) % 400) * 5.0;            // 400 distinct amounts -> many ties
        big[i].timestamp = clock((long)((long long)i * 86399 / N));   // chronological arrival
    }
    runTest("50,000 transactions in one day", big, N, 5);
    double n2 = (double)N * N / 2.0, nlogn = N * log2((double)N);
    cout << "For comparison: n*log2(n) = " << fixed << setprecision(0) << nlogn << ",  n(n-1)/2 = " << n2 << "  (quadratic sorts)\n";
    delete[] big;
    Transaction one[] = {{9,"Solo",1.0,"00:00:01"}};
    runTest("Single transaction", one, 1, 1);
    return 0;
}