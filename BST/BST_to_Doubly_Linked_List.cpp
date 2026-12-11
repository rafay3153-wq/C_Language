// ============================================================================
// HomeLink Solutions: convert a BST of properties into a sorted Doubly Linked
// List using in-order traversal (in place - the same nodes are re-linked).
// ============================================================================
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
struct Property {
    int id;                
    string location;       
    long long price;      
    Property* left;
    Property* right;
    Property(int i, const string& loc, long long p) : id(i), location(loc), price(p), left(nullptr), right(nullptr) {}
};
Property* insertBST(Property* root, int id, const string& loc, long long price) {
    if (!root) return new Property(id, loc, price);
    if (id < root->id)      root->left  = insertBST(root->left,  id, loc, price);
    else if (id > root->id) root->right = insertBST(root->right, id, loc, price);
    else cout << "  (duplicate Property ID " << id << " ignored)\n";
    return root;
}
void printProp(const Property* p) {
    cout << "  ID=" << setw(4) << p->id << " | " << left << setw(11) << p->location << right
         << " | Price=" << p->price << "\n";
}
void inorderBST(const Property* r) {              
    if (!r) return;
    inorderBST(r->left);
    printProp(r);
    inorderBST(r->right);
}
void freeBST(Property* r) {
    if (!r) return;
    freeBST(r->left); freeBST(r->right); delete r;
}
void printChain(const Property* head, const Property* tail) {
    cout << "      DLL so far: NULL <-> ";
    for (const Property* c = head; c; c = c->right) { cout << c->id << " <-> "; if (c == tail) break; }
    cout << "NULL\n";
}
void bstToDLL(Property* root, Property*& head, Property*& tail, bool trace) {
    if (!root) return;                              
    bstToDLL(root->left, head, tail, trace);       
    if (tail == nullptr) {                         
        head = root;
        root->left = nullptr;                      
    } else {
        tail->right = root;                        
        root->left  = tail;                         
    }
    tail = root;                                  
    if (trace) { cout << "    visited " << root->id << (head == root ? "  (becomes HEAD)" : "") << "\n"; printChain(head, tail); }
 
    bstToDLL(root->right, head, tail, trace);      
}
void displayForward(const Property* head) {
    cout << "Forward (head -> tail, ascending):\n";
    if (!head) { cout << "  (list is empty)\n"; return; }
    for (const Property* c = head; c; c = c->right) printProp(c);
}
void displayReverse(const Property* tail) {
    cout << "Reverse (tail -> head, descending):\n";
    if (!tail) { cout << "  (list is empty)\n"; return; }
    for (const Property* c = tail; c; c = c->left) printProp(c);
}
void displayRange(const Property* head, int lo, int hi) {
    cout << "Range query: Property IDs from " << lo << " to " << hi << "\n";
    if (lo > hi) { int t = lo; lo = hi; hi = t; cout << "  (bounds were reversed - swapped)\n"; }
    bool any = false;
    for (const Property* c = head; c && c->id <= hi; c = c->right)
        if (c->id >= lo) { printProp(c); any = true; }
    if (!any) cout << "  (no properties in this range)\n";
}
void freeDLL(Property* head) {                      
    while (head) { Property* n = head->right; delete head; head = n; }
}
void runTest(const string& title, const int ids[], const string loc[], const long long price[], int n,
             bool trace, int lo, int hi) {
    cout << "\n==================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "==================================================================\n";
    Property* root = nullptr;
    for (int i = 0; i < n; i++) root = insertBST(root, ids[i], loc[i], price[i]);
    cout << "BST in-order traversal (before conversion):\n";
    if (!root) cout << "  (tree is empty)\n"; else inorderBST(root);
    Property *head = nullptr, *tail = nullptr;
    if (trace) cout << "\nConversion trace:\n";
    bstToDLL(root, head, tail, trace);
    cout << "\nConversion done. head = " << (head ? to_string(head->id) : "NULL")
         << ", tail = " << (tail ? to_string(tail->id) : "NULL") << "\n\n";
    displayForward(head);
    cout << "\n";
    displayReverse(tail);
    cout << "\n";
    displayRange(head, lo, hi);
    freeDLL(head);
}
int main() {
    // ---- Test 1: main sample ----------------------------------------------
    int ids[] = {150, 100, 200, 80, 120, 170, 250, 110, 180};
    string loc[] = {"Islamabad","Lahore","Karachi","Peshawar","Multan","Quetta","Faisalabad","Rawalpindi","Sialkot"};
    long long pr[] = {25000000, 18500000, 32000000, 9500000, 14000000, 21000000, 27500000, 12000000, 16500000};
    runTest("Main sample - 9 properties, range 120..180", ids, loc, pr, 9, true, 120, 180);
    // ---- Test 2: empty BST ------------------------------------------------
    runTest("Empty BST", nullptr, nullptr, nullptr, 0, true, 10, 50);
    // ---- Test 3: single property -------------------------------------------
    int id1[] = {500}; string l1[] = {"Islamabad"}; long long p1[] = {30000000};
    runTest("Single property", id1, l1, p1, 1, true, 100, 600);
    // ---- Test 4: completely left-skewed BST ---------------------------------
    int id2[] = {50, 40, 30, 20, 10}; string l2[] = {"Lahore","Karachi","Multan","Quetta","Sialkot"};
    long long p2[] = {5000000, 4000000, 3000000, 2000000, 1000000};
    runTest("Left-skewed BST (50,40,30,20,10)", id2, l2, p2, 5, true, 20, 40);
    // ---- Test 5: completely right-skewed BST --------------------------------
    int id3[] = {10, 20, 30, 40, 50};
    runTest("Right-skewed BST (10,20,30,40,50)", id3, l2, p2, 5, false, 45, 100);
    // ---- Test 6: range with no matches / reversed bounds ---------------------
    runTest("Range edge cases on main sample (no match, then reversed bounds)", ids, loc, pr, 9, false, 300, 400);
    runTest("Range with reversed bounds (180..120)", ids, loc, pr, 9, false, 180, 120);
    return 0;
}