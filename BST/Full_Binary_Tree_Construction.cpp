// ============================================================================
// Organizational Hierarchy Reconstruction Using a Full Binary Tree
// Rebuilds a Full Binary Tree from its PREORDER and POSTORDER traversals.
// ============================================================================
#include <iostream>
#include <string>
using namespace std;
struct Node {
    string name;   
    Node* left;   
    Node* right;   
    Node(const string& n) : name(n), left(nullptr), right(nullptr) {}
};
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
static void indent(int d) { for (int i = 0; i < d; i++) cout << "    "; }
Node* build(const string pre[], int preL, int preR, const string post[], int postL, int postR, int depth, bool trace, string& err) {
    int n = preR - preL + 1;
    if (n != postR - postL + 1) { err = "segment lengths differ"; return nullptr; }
    if (n % 2 == 0) { err = "even number of nodes cannot form a full binary tree"; return nullptr; }
    if (pre[preL] != post[postR]) {
        err = "root mismatch: preorder says '" + pre[preL] + "' but postorder says '" + post[postR] + "'";
        return nullptr;
    }
    Node* root = new Node(pre[preL]);
    if (n == 1) {                                   
        if (trace) { indent(depth); cout << "leaf   " << root->name << "\n"; }
        return root;
    }
    const string& leftRoot = pre[preL + 1];
    int idx = -1;
    for (int i = postL; i < postR; i++)
        if (post[i] == leftRoot) { idx = i; break; }
    if (idx == -1) {
        err = "'" + leftRoot + "' (left child of '" + root->name + "') not found in postorder segment";
        delete root;
        return nullptr;
    }
    int leftSize  = idx - postL + 1;                
    int rightSize = n - 1 - leftSize;               
    if (rightSize < 1) {
        err = "'" + root->name + "' would have only one child (not a full binary tree)";
        delete root;
        return nullptr;
    }
    if (trace) {
        indent(depth);
        cout << "node   " << root->name << "  pre[" << preL << ".." << preR << "] post[" << postL << ".." << postR
             << "]  leftRoot=" << leftRoot << "  idx(post)=" << idx
             << "  leftSize=" << leftSize << "  rightSize=" << rightSize << "\n";
    }
    root->left = build(pre, preL + 1, preL + leftSize, post, postL, idx, depth + 1, trace, err);
    if (!root->left) { freeTree(root); return nullptr; }
    root->right = build(pre, preL + leftSize + 1, preR, post, idx + 1, postR - 1, depth + 1, trace, err);
    if (!root->right) { freeTree(root); return nullptr; }
    return root;
}
bool isFull(Node* r) {                             
    if (!r) return true;
    if ((r->left == nullptr) != (r->right == nullptr)) return false;
    return isFull(r->left) && isFull(r->right);
}
int countNodes(Node* r) { return r ? 1 + countNodes(r->left) + countNodes(r->right) : 0; }
void preorder (Node* r, string out[], int& k) { if (!r) return; out[k++] = r->name; preorder(r->left, out, k); preorder(r->right, out, k); }
void postorder(Node* r, string out[], int& k) { if (!r) return; postorder(r->left, out, k); postorder(r->right, out, k); out[k++] = r->name; }
void printSeq(const string a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ", " : "");
    cout << "\n";
}
void levelOrder(Node* root) {
    int n = countNodes(root);
    Node** q = new Node*[n];
    int head = 0, tail = 0, level = 0;
    q[tail++] = root;
    while (head < tail) {
        int cnt = tail - head;
        cout << "  Level " << level++ << ": ";
        for (int i = 0; i < cnt; i++) {
            Node* c = q[head++];
            cout << c->name << (i + 1 < cnt ? "  |  " : "");
            if (c->left)  q[tail++] = c->left;
            if (c->right) q[tail++] = c->right;
        }
        cout << "\n";
    }
    delete[] q;
}
void printSideways(Node* r, int d) {
    if (!r) return;
    printSideways(r->right, d + 1);
    for (int i = 0; i < d; i++) cout << "      ";
    cout << r->name << "\n";
    printSideways(r->left, d + 1);
}
void printRoles(Node* r, int d) {
    if (!r) return;
    const char* role[] = {"CEO", "Manager", "Team Lead", "Developer"};
    for (int i = 0; i < d; i++) cout << "  ";
    cout << r->name << "  ->  " << (d < 4 ? role[d] : "Employee") << "\n";
    printRoles(r->left, d + 1);
    printRoles(r->right, d + 1);
}
void runTest(const string& title, const string pre[], int nPre, const string post[], int nPost, bool trace) {
    cout << "\n==================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "==================================================================\n";
    cout << "Preorder  : "; printSeq(pre, nPre);
    cout << "Postorder : "; printSeq(post, nPost);
    string err;
    Node* root = nullptr;
    if (nPre == 0 || nPost == 0) err = "empty traversal";
    else if (nPre != nPost)      err = "preorder and postorder have different lengths";
    else {
        if (trace) cout << "\n--- Reconstruction trace ---\n";
        root = build(pre, 0, nPre - 1, post, 0, nPost - 1, 0, trace, err);
    }
    if (root) {
        string* p = new string[nPre]; string* q = new string[nPre];
        int a = 0, b = 0;
        preorder(root, p, a); postorder(root, q, b);
        bool ok = (a == nPre && b == nPre);
        for (int i = 0; ok && i < nPre; i++) ok = (p[i] == pre[i] && q[i] == post[i]);
        delete[] p; delete[] q;
        if (!ok)            { err = "reconstructed tree does not reproduce the given traversals (duplicate names?)"; freeTree(root); root = nullptr; }
        else if (!isFull(root)) { err = "reconstructed tree is not full"; freeTree(root); root = nullptr; }
    }
    if (!root) {
        cout << "\nRESULT: INVALID INPUT -> " << err << "\n";
        return;
    }
    cout << "\nRESULT: valid Full Binary Tree reconstructed (" << countNodes(root) << " nodes). "
         << "Every non-leaf node has exactly 2 children: " << (isFull(root) ? "YES" : "NO") << "\n";
    cout << "\nLevel-order view:\n";
    levelOrder(root);
    cout << "\nTree (rotated 90 degrees, root at left):\n";
    printSideways(root, 0);
    if (countNodes(root) > 1) { cout << "\nRoles (by depth):\n"; printRoles(root, 0); }
    int n = countNodes(root);
    string* p = new string[n]; string* q = new string[n];
    int a = 0, b = 0;
    preorder(root, p, a); postorder(root, q, b);
    cout << "\nVerification - preorder of rebuilt tree  : "; printSeq(p, n);
    cout << "Verification - postorder of rebuilt tree : "; printSeq(q, n);
    cout << "Matches the supplied sequences: YES\n";
    delete[] p; delete[] q;
    freeTree(root);                                 
}
int main() {
    // ---- Test 1: the given TechTree Inc. hierarchy -------------------------
    const string pre1[]  = {"CEO","Manager1","TeamLead1","Developer1","Developer2","TeamLead2","Developer3","Developer4",
                            "Manager2","TeamLead3","Developer5","Developer6","TeamLead4","Developer7","Developer8"};
    const string post1[] = {"Developer1","Developer2","TeamLead1","Developer3","Developer4","TeamLead2","Manager1",
                            "Developer5","Developer6","TeamLead3","Developer7","Developer8","TeamLead4","Manager2","CEO"};
    runTest("Given valid hierarchy (15 employees)", pre1, 15, post1, 15, true);
    // ---- Test 2: single-node tree -----------------------------------------
    const string pre2[]  = {"CEO"};
    const string post2[] = {"CEO"};
    runTest("Single-node tree (only the CEO)", pre2, 1, post2, 1, true);
    // ---- Test 3: small valid tree (CEO with one Manager and one Developer) -
    const string pre3[]  = {"CEO","Manager1","Developer1","Developer2","Manager2"};
    const string post3[] = {"Developer1","Developer2","Manager1","Manager2","CEO"};
    runTest("Small valid tree (5 nodes, unbalanced shape)", pre3, 5, post3, 5, false);
    // ---- Invalid cases -----------------------------------------------------
    const string pre4[]  = {"CEO","Manager1","Developer1","Developer2"};
    const string post4[] = {"Developer1","Developer2","Manager1","CEO"};
    runTest("INVALID: even number of nodes", pre4, 4, post4, 4, false);
    const string pre5[]  = {"CEO","Manager1","Developer1"};
    const string post5[] = {"Developer1","Manager1","CEO"};
    runTest("INVALID: chain (each node has a single child)", pre5, 3, post5, 3, false);
    const string pre6[]  = {"CEO","Manager1","Developer1","Developer2","Developer3"};
    const string post6[] = {"Developer1","Developer2","Manager1","Developer3","TeamLead9"};
    runTest("INVALID: roots of the two sequences differ", pre6, 5, post6, 5, false);
    const string pre7[]  = {"CEO","Manager1","Developer1","Developer2","Manager2"};
    const string post7[] = {"Developer1","Developer2","Manager9","Manager2","CEO"};
    runTest("INVALID: left child missing from postorder", pre7, 5, post7, 5, false);
    const string pre8[]  = {"CEO","Manager1","Developer1"};
    const string post8[] = {"Developer1","Manager1"};
    runTest("INVALID: sequences of different length", pre8, 3, post8, 2, false);
    runTest("INVALID: empty input", pre8, 0, post8, 0, false);
    return 0;
}