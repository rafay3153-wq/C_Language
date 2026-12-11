// ============================================================================
// Network failure analysis: connected components with BFS, isolated vertices,
// minimum number of links needed to restore connectivity.
// ============================================================================
#include <iostream>
using namespace std;
struct Node {
    int to;
    Node* next;
};
class Graph {
    int n;                                     
    Node** adj;                                
public:
    Graph(int vertices) : n(vertices), adj(new Node*[vertices]) { for (int i = 0; i < n; i++) adj[i] = nullptr; }
    ~Graph() {
        for (int i = 0; i < n; i++) { Node* c = adj[i]; while (c) { Node* t = c->next; delete c; c = t; } }
        delete[] adj;
    }
    int size() const { return n; }
    static char lbl(int v) { return char('A' + v); }
    void addDirected(int u, int v) {
        Node* e = new Node{v, nullptr};
        if (!adj[u] || v < adj[u]->to) { e->next = adj[u]; adj[u] = e; return; }
        Node* c = adj[u];
        while (c->next && c->next->to < v) c = c->next;
        e->next = c->next; c->next = e;
    }
    bool hasEdge(int u, int v) const { for (Node* c = adj[u]; c; c = c->next) if (c->to == v) return true; return false; }
    void addEdge(int u, int v) { if (u == v || hasEdge(u, v)) return; addDirected(u, v); addDirected(v, u); }
    int degree(int v) const { int d = 0; for (Node* c = adj[v]; c; c = c->next) d++; return d; }
    void print() const {
        for (int u = 0; u < n; u++) {
            cout << "  " << lbl(u) << " -> ";
            if (!adj[u]) cout << "(none)";
            for (Node* c = adj[u]; c; c = c->next) cout << lbl(c->to) << (c->next ? ", " : "");
            cout << "\n";
        }
    }
    // BFS from 'start' over unvisited vertices. Returns the number of vertices reached,
    // stores them (in visiting order) in out[]. Marks them visited[].
    int bfs(int start, bool visited[], int out[], bool show) const {
        int* q = new int[n]; int head = 0, tail = 0, k = 0;
        visited[start] = true; q[tail++] = start;
        while (head < tail) {
            int u = q[head++];
            out[k++] = u;
            for (Node* c = adj[u]; c; c = c->next)
                if (!visited[c->to]) { visited[c->to] = true; q[tail++] = c->to; }
            if (show) {
                cout << "      dequeue " << lbl(u) << "  queue = [";
                for (int i = head; i < tail; i++) cout << lbl(q[i]) << (i + 1 < tail ? ", " : "");
                cout << "]\n";
            }
        }
        delete[] q;
        return k;
    }
    void showVisited(const bool vis[]) const {
        cout << "      visited status: ";
        for (int i = 0; i < n; i++) cout << lbl(i) << "=" << (vis[i] ? "T" : "F") << (i + 1 < n ? "  " : "\n");
    }
    // Fills comp[v] with the component number of every vertex; returns the number of components.
    int findConnectedComponents(int comp[], bool verbose) const {
        bool* vis = new bool[n];
        for (int i = 0; i < n; i++) { vis[i] = false; comp[i] = -1; }
        int count = 0;
        int* out = new int[n];
        for (int v = 0; v < n; v++) {                      
            if (vis[v]) continue;
            if (verbose) cout << "  New traversal from " << lbl(v) << ":\n";
            int k = bfs(v, vis, out, verbose);
            for (int i = 0; i < k; i++) comp[out[i]] = count;
            if (verbose) {
                cout << "    Component " << count + 1 << " = {";
                for (int i = 0; i < k; i++) cout << lbl(out[i]) << (i + 1 < k ? ", " : "");
                cout << "}\n";
                showVisited(vis);
            }
            count++;
        }
        delete[] vis; delete[] out;
        return count;
    }
}; 
void analyse(const string& title, Graph& g, bool restore) {
    int n = g.size();
    cout << "\n==================================================================\n";
    cout << "TEST: " << title << "\n";
    cout << "==================================================================\n";
    cout << "Adjacency list:\n"; g.print();
    if (n == 0) { cout << "Empty graph: 0 components.\n"; return; }
    // Reachability from A with a single BFS
    bool* vis = new bool[n]; for (int i = 0; i < n; i++) vis[i] = false;
    int* order = new int[n];
    int reach = g.bfs(0, vis, order, false);
    cout << "\nSingle BFS from A reaches " << reach << " of " << n << " vertices: ";
    for (int i = 0; i < reach; i++) cout << Graph::lbl(order[i]) << " ";
    cout << "\nNot reachable from A: ";
    bool any = false;
    for (int i = 0; i < n; i++) if (!vis[i]) { cout << Graph::lbl(i) << " "; any = true; }
    if (!any) cout << "(none)";
    cout << "\n";
    // Connected components
    cout << "\nFinding connected components:\n";
    int* comp = new int[n];
    int c = g.findConnectedComponents(comp, true);
    cout << "\nComponents found: " << c << "\n";
    for (int k = 0; k < c; k++) {
        cout << "  Component " << k + 1 << ": {";
        bool first = true;
        for (int v = 0; v < n; v++) if (comp[v] == k) { cout << (first ? "" : ", ") << Graph::lbl(v); first = false; }
        cout << "}\n";
    }
    cout << "Isolated vertices: ";
    any = false;
    for (int v = 0; v < n; v++) if (g.degree(v) == 0) { cout << Graph::lbl(v) << " "; any = true; }
    if (!any) cout << "(none)";
    cout << "\nGraph is " << (c == 1 ? "CONNECTED" : "DISCONNECTED") << "\n";
    cout << "Minimum number of additional links = components - 1 = " << c - 1 << "\n";
    if (restore && c > 1) {
        cout << "\nRestoring: link the first vertex of each component to the first vertex of the next one:\n";
        int* rep = new int[c];                         // representative (first vertex) of each component
        for (int k = 0; k < c; k++) for (int v = n - 1; v >= 0; v--) if (comp[v] == k) rep[k] = v;
        for (int k = 0; k + 1 < c; k++) {
            g.addEdge(rep[k], rep[k + 1]);
            cout << "  added link " << Graph::lbl(rep[k]) << " - " << Graph::lbl(rep[k + 1]) << "\n";
        }
        delete[] rep;
        cout << "\nAdjacency list after restoration:\n"; g.print();
        for (int i = 0; i < n; i++) vis[i] = false;
        cout << "\nBFS from A on the restored network:\n";
        reach = g.bfs(0, vis, order, true);
        cout << "BFS order: ";
        for (int i = 0; i < reach; i++) cout << Graph::lbl(order[i]) << (i + 1 < reach ? " -> " : "\n");
        cout << "All " << n << " servers reachable from A: " << (reach == n ? "YES" : "NO") << "\n";
        int* comp2 = new int[n];
        cout << "Components after restoration: " << g.findConnectedComponents(comp2, false) << "\n";
        delete[] comp2;
    }
    delete[] vis; delete[] order; delete[] comp;
}
int main() {
    // ---- Test 1: the network of the question (A..G) -------------------------
    Graph g(7);
    g.addEdge(0, 1); 
    g.addEdge(0, 2); 
    g.addEdge(1, 2); 
    g.addEdge(3, 4); 
    g.addEdge(4, 5); 
    g.addEdge(3, 5); 
    // G (index 6) has no link -> isolated vertex
    analyse("Given network after the hardware failure", g, true);
    // ---- Test 2: already connected graph ------------------------------------
    Graph h(4);
    h.addEdge(0, 1); h.addEdge(1, 2); h.addEdge(2, 3);
    analyse("Edge case: already connected (path A-B-C-D)", h, true);
    // ---- Test 3: every vertex isolated --------------------------------------
    Graph iso(4);
    analyse("Edge case: no links at all (4 isolated vertices)", iso, true);
    // ---- Test 4: single vertex ----------------------------------------------
    Graph one(1);
    analyse("Edge case: single vertex", one, true);
    // ---- Test 5: empty graph -------------------------------------------------
    Graph none(0);
    analyse("Edge case: empty graph", none, true);
    return 0;
}