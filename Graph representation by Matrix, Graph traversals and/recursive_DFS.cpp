#include <iostream>
using namespace std;
#define MAX 5
int adjMatrix[MAX][MAX];
bool visited[MAX];
void DFS(int vertex) {
    visited[vertex] = true;
    cout << char('S' + vertex) << " ";
    for(int i = 0; i < MAX; i++) {

        if(adjMatrix[vertex][i] == 1 &&
           visited[i] == false) {
            DFS(i);
        }
    }
}
int main() {
    for(int i = 0; i < MAX; i++) {
        visited[i] = false;
        for(int j = 0; j < MAX; j++) {
            adjMatrix[i][j] = 0;
        }
    }
    adjMatrix[0][1] = adjMatrix[1][0] = 1;
    adjMatrix[0][2] = adjMatrix[2][0] = 1;
    adjMatrix[0][3] = adjMatrix[3][0] = 1;
    adjMatrix[1][4] = adjMatrix[4][1] = 1;
    adjMatrix[2][4] = adjMatrix[4][2] = 1;
    adjMatrix[3][4] = adjMatrix[4][3] = 1;
    cout << "DFS: ";
    DFS(0);
    return 0;
}
