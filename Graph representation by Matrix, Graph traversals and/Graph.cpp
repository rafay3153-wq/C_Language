#include <iostream>
#include <queue>
#include <climits>
using namespace std;
#define V 5
// Graph using Adjacency Matrix
int adjMatrix[V][V];
int weightMatrix[V][V];
// DFS visited array
bool visited[V];
// Adjacency List structures
struct Edge {
    int data;
    Edge* next;
};
struct Node {
    int data;
    Edge* head;
    Edge* tail;
    Node* next;
};
Node* head = NULL;
Node* tail = NULL;
// Labels of vertices
char labels[V] = {'S', 'A', 'B', 'C', 'D'};
// Initialize graphs
void initialize() {
    for(int i = 0; i < V; i++) {
        visited[i] = false;
        for(int j = 0; j < V; j++) {
            adjMatrix[i][j] = 0;
            weightMatrix[i][j] = 0;
        }
    }
}
// Add vertex to adjacency list
void insertVertex(int data) {
    Node* temp = new Node;
    temp->data = data;
    temp->head = NULL;
    temp->tail = NULL;
    temp->next = NULL;
    if(head == NULL) {
        head = tail = temp;
    }
    else {
        tail->next = temp;
        tail = temp;
    }
}
// Find vertex in adjacency list
Node* findVertex(int data) {
    Node* temp = head;
    while(temp != NULL) {
        if(temp->data == data)
            return temp;
        temp = temp->next;
    }

    return NULL;
}
// Add edge to adjacency list
void addListEdge(int source, int destination) {
    Node* temp = findVertex(source);
    if(temp == NULL || findVertex(destination) == NULL) {
        cout << "Vertex not found!\n";
        return;
    }
    Edge* e = new Edge;
    e->data = destination;
    e->next = NULL;
    if(temp->head == NULL) {
        temp->head = temp->tail = e;
    }
    else {
        temp->tail->next = e;
        temp->tail = e;
    }
}
// Display adjacency list
void displayList() {
    Node* temp = head;
    cout << "\nAdjacency List:\n";
    while(temp != NULL) {
        cout << temp->data << " -> ";
        Edge* e = temp->head;
        while(e != NULL) {
            cout << e->data << " ";
            e = e->next;
        }
        cout << endl;
        temp = temp->next;
    }
}
// Delete edge from adjacency list
void deleteListEdge(int source, int destination) {
    Node* temp = findVertex(source);
    if(temp == NULL) {
        cout << "Source vertex not found!\n";
        return;
    }
    Edge* current = temp->head;
    Edge* previous = NULL;
    while(current != NULL) {
        if(current->data == destination) {
            if(previous == NULL)
                temp->head = current->next;
            else
                previous->next = current->next;
            if(current == temp->tail)
                temp->tail = previous;
            delete current;
            cout << "Edge deleted successfully.\n";
            return;
        }
        previous = current;
        current = current->next;
    }
    cout << "Edge not found!\n";
}
// Add undirected edge to matrix
void addMatrixEdge(int u, int v) {
    adjMatrix[u][v] = 1;
    adjMatrix[v][u] = 1;
}
// Display adjacency matrix
void displayMatrix() {
    cout << "\nAdjacency Matrix:\n";
    cout << "  ";
    for(int i = 0; i < V; i++)
        cout << labels[i] << " ";
    cout << endl;
    for(int i = 0; i < V; i++) {
        cout << labels[i] << " ";
        for(int j = 0; j < V; j++)
            cout << adjMatrix[i][j] << " ";
        cout << endl;
    }
}
// Find adjacent unvisited vertex
int getAdjacent(int vertex) {
    for(int i = 0; i < V; i++) {
        if(adjMatrix[vertex][i] == 1 &&
           !visited[i]) {
            return i;
        }
    }

    return -1;
}
// Iterative DFS using stack
void iterativeDFS() {
    int stack[V];
    int top = -1;

    for(int i = 0; i < V; i++)
        visited[i] = false;
    visited[0] = true;
    cout << labels[0] << " ";
    stack[++top] = 0;
    while(top != -1) {
        int vertex = getAdjacent(stack[top]);
        if(vertex == -1) {
            top--;
        }
        else {
            visited[vertex] = true;
            cout << labels[vertex] << " ";
            stack[++top] = vertex;
        }
    }
    cout << endl;
}
// Recursive DFS
void recursiveDFS(int vertex) {
    visited[vertex] = true;
    cout << labels[vertex] << " ";
    for(int i = 0; i < V; i++) {
        if(adjMatrix[vertex][i] == 1 &&
           !visited[i]) {
            recursiveDFS(i);
        }
    }
}
// BFS using queue
void BFS(int start) {
    queue<int> q;
    for(int i = 0; i < V; i++)
        visited[i] = false;
    visited[start] = true;
    q.push(start);
    while(!q.empty()) {
        int vertex = q.front();
        q.pop();
        cout << labels[vertex] << " ";
        for(int i = 0; i < V; i++) {
            if(adjMatrix[vertex][i] == 1 &&
               !visited[i]) {

                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}
// Dijkstra's Algorithm
void dijkstra(int start) {
    int distance[V];
    bool selected[V];
    for(int i = 0; i < V; i++) {
        distance[i] = INT_MAX;
        selected[i] = false;
    }
    distance[start] = 0;
    for(int count = 0; count < V; count++) {
        int minimum = INT_MAX;
        int u = -1;
        for(int i = 0; i < V; i++) {
            if(!selected[i] && distance[i] < minimum) {
                minimum = distance[i];
                u = i;
            }
        }
        if(u == -1)
            break;
        selected[u] = true;
        for(int v = 0; v < V; v++) {
            if(weightMatrix[u][v] > 0 &&
               !selected[v] &&
               distance[u] != INT_MAX &&
               distance[u] + weightMatrix[u][v] < distance[v]) {

                distance[v] = distance[u] + weightMatrix[u][v];
            }
        }
    }
    cout << "\nShortest distances from "
         << labels[start] << ":\n";
    for(int i = 0; i < V; i++) {
        cout << labels[i] << " : ";
        if(distance[i] == INT_MAX)
            cout << "Unreachable";
        else
            cout << distance[i];
        cout << endl;
    }
}
// Main function
int main() {
    initialize();
    // Create undirected graph
    addMatrixEdge(0, 1);
    addMatrixEdge(0, 2);
    addMatrixEdge(0, 3);
    addMatrixEdge(1, 4);
    addMatrixEdge(2, 4);
    addMatrixEdge(3, 4);
    // Weighted graph for Dijkstra
    weightMatrix[0][1] = weightMatrix[1][0] = 4;
    weightMatrix[0][2] = weightMatrix[2][0] = 2;
    weightMatrix[1][2] = weightMatrix[2][1] = 1;
    weightMatrix[1][4] = weightMatrix[4][1] = 5;
    weightMatrix[2][4] = weightMatrix[4][2] = 8;
    weightMatrix[2][3] = weightMatrix[3][2] = 10;
    weightMatrix[3][4] = weightMatrix[4][3] = 2;
    // Create adjacency list vertices
    for(int i = 0; i < V; i++)
        insertVertex(i + 1);
    // Create adjacency list edges
    addListEdge(1, 2);
    addListEdge(1, 3);
    addListEdge(1, 4);
    addListEdge(2, 5);
    addListEdge(3, 5);
    addListEdge(4, 5);
    int choice;
    do {
        cout << "\n===== LAB 11 GRAPH IMPLEMENTATION =====\n";
        cout << "1. Display Adjacency Matrix\n";
        cout << "2. Display Adjacency List\n";
        cout << "3. Delete Edge from Adjacency List\n";
        cout << "4. Iterative DFS\n";
        cout << "5. Recursive DFS\n";
        cout << "6. BFS\n";
        cout << "7. Dijkstra Algorithm\n";
        cout << "0. Exit\n";
        cout << "\nEnter choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                displayMatrix();
                break;
            case 2:
                displayList();
                break;
            case 3: {
                int u, v;
                cout << "Enter source and destination: ";
                cin >> u >> v;
                deleteListEdge(u, v);
                break;
            }
            case 4:
                cout << "Iterative DFS: ";
                iterativeDFS();
                break;
            case 5:
                for(int i = 0; i < V; i++)
                    visited[i] = false;
                cout << "Recursive DFS: ";
                recursiveDFS(0);
                cout << endl;
                break;
            case 6:
                cout << "BFS: ";
                BFS(0);
                break;
            case 7: {
                int start;
                cout << "Enter starting vertex (0-4): ";
                cin >> start;
                if(start >= 0 && start < V)
                    dijkstra(start);
                else
                    cout << "Invalid vertex!\n";
                break;
            }
            case 0:
                cout << "Program terminated.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 0);
    return 0;
}
