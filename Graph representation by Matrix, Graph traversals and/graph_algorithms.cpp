// ============================================================================
// Sales transactions: BST insertion/deletion, then Max Heap + Heap Sort.
// Deletion of a node with two children uses the IN-ORDER PREDECESSOR
// ============================================================================
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
struct Transaction {
    int id;                 
    string product;        
    int amount;             
    string timestamp;      
    Transaction* left;
    Transaction* right;
    Transaction(int i, const string& p, int a, const string& t)
        : id(i), product(p), amount(a), timestamp(t), left(nullptr), right(nullptr) {}
};
Transaction* insertBST(Transaction* r, int id, const string& prod, int amt, const string& ts) {
    if (!r) return new Transaction(id, prod, amt, ts);
    if (amt < r->amount)      r->left  = insertBST(r->left,  id, prod, amt, ts);
    else if (amt > r->amount) r->right = insertBST(r->right, id, prod, amt, ts);
    return r;                                  
}
Transaction* searchBST(Transaction* r, int amt) {
    if (!r || r->amount == amt) return r;
    return amt < r->amount ? searchBST(r->left, amt) : searchBST(r->right, amt);
}
Transaction* maxNode(Transaction* r) { while (r && r->right) r = r->right; return r; }
// Delete 'amt'. 'found' reports whether the key existed. 'kind' describes the case.
Transaction* deleteBST(Transaction* r, int amt, bool& found, string& kind) {
    if (!r) return nullptr;                      // key not present
    if (amt < r->amount)      r->left  = deleteBST(r->left,  amt, found, kind);
    else if (amt > r->amount) r->right = deleteBST(r->right, amt, found, kind);
    else {
        found = true;
        if (!r->left && !r->right) {            
            kind = "leaf node (no child)";
            delete r; return nullptr;
        }
        if (!r->left || !r->right) {             
            kind = "node with ONE child";
            Transaction* child = r->left ? r->left : r->right;
            delete r; return child;
        }
        kind = "node with TWO children (in-order predecessor used)";   
        Transaction* pred = maxNode(r->left);    
        // copy the predecessor's data into this node, then delete the predecessor
        r->id = pred->id; r->product = pred->product; r->amount = pred->amount; r->timestamp = pred->timestamp;
        bool f2; string k2;
        r->left = deleteBST(r->left, pred->amount, f2, k2);
    }
    return r;
}
void inorder(const Transaction* r, bool& first) {
    if (!r) return;
    inorder(r->left, first);
    cout << (first ? "" : ", ") << r->amount; first = false;
    inorder(r->right, first);
}
void printInorder(const Transaction* r) { bool f = true; cout << "  In-order : "; inorder(r, f); cout << "\n"; }
void printTree(const Transaction* r, int d) {   
    if (!r) return;
    printTree(r->right, d + 1);
    for (int i = 0; i < d; i++) cout << "        ";
    cout << r->amount << "\n";
    printTree(r->left, d + 1);
}
int height(const Transaction* r) { if (!r) return 0; int a = height(r->left), b = height(r->right); return 1 + (a > b ? a : b); }
void balanceTable(const Transaction* r) {
    if (!r) return;
    balanceTable(r->left);
    int bf = height(r->left) - height(r->right);
    cout << "    node " << setw(5) << r->amount << "  height=" << height(r)
         << "  BF=" << showpos << bf << noshowpos << ((bf > 1 || bf < -1) ? "   <-- IMBALANCE (AVL violated)" : "") << "\n";
    balanceTable(r->right);
}
bool isAVL(const Transaction* r) {
    if (!r) return true;
    int bf = height(r->left) - height(r->right);
    return bf >= -1 && bf <= 1 && isAVL(r->left) && isAVL(r->right);
}
void freeBST(Transaction* r) { if (!r) return; freeBST(r->left); freeBST(r->right); delete r; }
void showState(const string& title, Transaction* root) {
    cout << "\n--- " << title << " ---\n";
    if (!root) { cout << "  (tree is empty)\n"; return; }
    printTree(root, 0);
    printInorder(root);
    cout << "  Balance factors:\n";
    balanceTable(root);
    cout << "  Satisfies AVL condition: " << (isAVL(root) ? "YES" : "NO") << "\n";
}
void deleteAndShow(Transaction*& root, int amt) {
    bool found = false; string kind;
    cout << "\n>>> Deleting amount " << amt << "\n";
    root = deleteBST(root, amt, found, kind);
    if (!found) { cout << "    Amount " << amt << " does not exist - nothing deleted.\n"; return; }
    cout << "    Case: " << kind << "\n";
    showState("BST after deleting " + to_string(amt), root);
}
class MaxHeap {
    int* a;         
    int size, cap;
    void grow() {                                  
        int* b = new int[cap * 2];
        for (int i = 0; i < size; i++) b[i] = a[i];
        delete[] a; a = b; cap *= 2;
    }
public:
    MaxHeap(int capacity = 4) : a(new int[capacity > 0 ? capacity : 1]), size(0), cap(capacity > 0 ? capacity : 1) {}
    ~MaxHeap() { delete[] a; }
    MaxHeap(const MaxHeap&) = delete;
    MaxHeap& operator=(const MaxHeap&) = delete;
    int count() const { return size; }
    bool empty() const { return size == 0; }
    // heapify(i): sift a[i] DOWN until both children are <= it
    void heapify(int i, int n, bool trace = false) {
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, largest = i;
            if (l < n && a[l] > a[largest]) largest = l;
            if (r < n && a[r] > a[largest]) largest = r;
            if (largest == i) return;
            if (trace) { cout << "      swap a[" << i << "]=" << a[i] << " with a[" << largest << "]=" << a[largest] << "\n"; }
            int t = a[i]; a[i] = a[largest]; a[largest] = t;
            i = largest;
        }
    }
    // buildMaxHeap(): heapify every internal node from the last parent up to the root
    void buildMaxHeap(const int src[], int n, bool trace = false) {
        while (cap < n) grow();
        for (int i = 0; i < n; i++) a[i] = src[i];
        size = n;
        if (trace) { cout << "    start : "; print(); }
        for (int i = n / 2 - 1; i >= 0; i--) {
            if (trace) cout << "    heapify index " << i << " (value " << a[i] << ")\n";
            heapify(i, size, trace);
            if (trace) { cout << "      ->    "; print(); }
        }
    }
    // insert(): add at the end, then sift UP
    void insert(int v) {
        if (size == cap) grow();
        int i = size++;
        a[i] = v;
        while (i > 0 && a[(i - 1) / 2] < a[i]) {
            int p = (i - 1) / 2;
            int t = a[p]; a[p] = a[i]; a[i] = t;
            i = p;
        }
    }
    // extractMax(): remove the root, move last element to root, heapify down
    bool extractMax(int& out) {
        if (size == 0) return false;
        out = a[0];
        a[0] = a[--size];
        heapify(0, size);
        return true;
    }
    // heapSort(): repeatedly extract the maximum -> output is DESCENDING order
    void heapSort(int result[], bool trace) {
        int k = 0, v;
        while (extractMax(v)) {
            result[k++] = v;
            if (trace) { cout << "    extracted " << setw(5) << v << "  -> heap now: "; print(); }
        }
    }
    bool isMaxHeap() const {                        
        for (int i = 0; i < size; i++) {
            int l = 2 * i + 1, r = 2 * i + 2;
            if (l < size && a[i] < a[l]) return false;
            if (r < size && a[i] < a[r]) return false;
        }
        return true;
    }
    void print() const {
        cout << "[";
        for (int i = 0; i < size; i++) cout << a[i] << (i + 1 < size ? ", " : "");
        cout << "]\n";
    }
    void showProperty() const {
        for (int i = 0; 2 * i + 1 < size; i++) {
            int l = 2 * i + 1, r = 2 * i + 2;
            cout << "    Parent " << a[i] << " >= Left " << a[l] << (a[i] >= a[l] ? " OK" : " FAIL");
            if (r < size) cout << "  and  Parent " << a[i] << " >= Right " << a[r] << (a[i] >= a[r] ? " OK" : " FAIL");
            cout << "\n";
        }
    }
    void printTree() const {                        
        int start = 0, width = 1, level = 0;
        while (start < size) {
            cout << "    Level " << level++ << ": ";
            for (int i = start; i < start + width && i < size; i++) cout << a[i] << "  ";
            cout << "\n";
            start += width; width *= 2;
        }
    }
};
void heapTest(const string& title, const int data[], int n, bool verbose) {
    cout << "\n------------------------------------------------------------\n";
    cout << "HEAP TEST: " << title << "\n";
    cout << "------------------------------------------------------------\n";
    cout << "  Input array : [";
    for (int i = 0; i < n; i++) cout << data[i] << (i + 1 < n ? ", " : "");
    cout << "]\n";
    MaxHeap h;
    h.buildMaxHeap(data, n, verbose);
    cout << "  Max Heap    : "; h.print();
    if (verbose) { h.printTree(); cout << "  Heap property check:\n"; h.showProperty(); }
    cout << "  isMaxHeap() = " << (h.isMaxHeap() ? "true" : "false") << "\n";
    int* res = new int[n > 0 ? n : 1];
    if (verbose) cout << "  Heap sort steps:\n";
    h.heapSort(res, verbose);
    cout << "  Descending  : [";
    for (int i = 0; i < n; i++) cout << res[i] << (i + 1 < n ? ", " : "");
    cout << "]\n";
    delete[] res;
}
int main() {
    cout << "################ PART 3.2 : BST INSERTION AND DELETION ################\n";
    int amounts[] = {4500, 2200, 5000, 1800, 3000, 4700, 5100, 2600, 1900};
    string prods[] = {"Laptop","Phone","Monitor","Keyboard","Printer","Tablet","Router","Mouse","Webcam"};
    string stamps[] = {"09:00","09:05","09:12","09:20","09:31","09:44","10:02","10:15","10:30"};
    Transaction* root = nullptr;
    for (int i = 0; i < 9; i++) root = insertBST(root, 1001 + i, prods[i], amounts[i], stamps[i]);
    showState("ORIGINAL BST (before any deletion)", root);
    deleteAndShow(root, 3000);       
    deleteAndShow(root, 5000);       
    deleteAndShow(root, 5100);       
    deleteAndShow(root, 7777);     
    cout << "\nFinal BST fails the AVL condition at 4500 (BF=+2, left child 2200 has BF=+1 -> LL case,\n"
            "fixed by a single RIGHT rotation - shown in the Class Part; AVL code is not required here).\n";
    cout << "\n\n################ PART 3.3 : MAX HEAP AND HEAP SORT ################\n";
    // Remaining amounts = original insertion order, keeping only amounts still present in the BST
    int remaining[9], n = 0;
    for (int i = 0; i < 9; i++) if (searchBST(root, amounts[i])) remaining[n++] = amounts[i];
    cout << "Transactions remaining after BST deletions (" << n << "): [";
    for (int i = 0; i < n; i++) cout << remaining[i] << (i + 1 < n ? ", " : "");
    cout << "]\n";
    heapTest("Remaining transactions (main test)", remaining, n, true);
    // insert() demonstration
    cout << "\n------------------------------------------------------------\n";
    cout << "HEAP TEST: insert() on the built heap\n";
    cout << "------------------------------------------------------------\n";
    MaxHeap h; h.buildMaxHeap(remaining, n);
    cout << "  Before insert: "; h.print();
    h.insert(6000); cout << "  insert(6000) : "; h.print();
    h.insert(1000); cout << "  insert(1000) : "; h.print();
    cout << "  isMaxHeap() = " << (h.isMaxHeap() ? "true" : "false") << "\n";
    // edge cases
    int empty0[1] = {0};
    heapTest("Empty input", empty0, 0, false);
    int single[] = {4200};
    heapTest("Single element", single, 1, false);
    int dup[] = {2600, 2600, 1800, 2600, 1800};
    heapTest("Duplicate amounts", dup, 5, false);
    int asc[] = {1800, 1900, 2200, 2600, 4500, 4700};
    heapTest("Already ascending (worst case for build)", asc, 6, false);
    int desc[] = {4700, 4500, 2600, 2200, 1900, 1800};
    heapTest("Already descending (already a heap)", desc, 6, false);
    MaxHeap e; int dummy;
    cout << "\nextractMax() on an empty heap returns " << (e.extractMax(dummy) ? "true" : "false") << " (handled safely)\n";
    freeBST(root);
    return 0;
}