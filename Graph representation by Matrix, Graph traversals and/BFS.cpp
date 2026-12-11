#include <iostream>
#include <queue>
using namespace std;
#define MAX 5
int adjMatrix[MAX][MAX];
bool visited[MAX];
void BFS(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while(!q.empty()) {
        int current = q.front();
        q.pop();
        cout << current << " ";
        for(int i = 0; i < MAX; i++) {
            if(adjMatrix[current][i] == 1 &&
               !visited[i]) {

                visited[i] = true;
                q.push(i);
            }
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
    cout << "BFS: ";
    BFS(0);
    return 0;
}
