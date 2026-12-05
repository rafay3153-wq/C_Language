#include <iostream>
#include <algorithm>
using namespace std;
int H[50];
int size = -1;
int parent(int i) {
    return (i - 1) / 2;
}
int leftChild(int i) {
    return (2 * i) + 1;
}
int rightChild(int i) {
    return (2 * i) + 2;
}
void shiftUp(int i) {
    while (i > 0 && H[parent(i)] < H[i]) {
        swap(H[parent(i)], H[i]);
        i = parent(i);
    }
}
void insert(int p) {
    if (size >= 49) {
        cout << "Heap is full!" << endl;
        return;
    }
    size++;
    H[size] = p;
    shiftUp(size);
}
void shiftDown(int i) {
    int maxIndex = i;
    int l = leftChild(i);
    if (l <= size && H[l] > H[maxIndex]) {
        maxIndex = l;
    }
    int r = rightChild(i);
    if (r <= size && H[r] > H[maxIndex]) {
        maxIndex = r;
    }
    if (i != maxIndex) {
        swap(H[i], H[maxIndex]);
        shiftDown(maxIndex);
    }
}
int extractMax() {
    if (size < 0) {
        cout << "Heap is empty!" << endl;
        return -1;
    }
    int result = H[0];
    H[0] = H[size];
    size--;
    if (size >= 0) {
        shiftDown(0);
    }
    return result;
}
void display() {
    if (size < 0) {
        cout << "Heap is empty!" << endl;
        return;
    }
    cout << "Heap elements: ";
    for (int i = 0; i <= size; i++) {
        cout << H[i] << " ";
    }

    cout << endl;
}
int main() {
    int choice, value;
    do {
        cout << "\n===== MAX HEAP MENU =====" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Extract Maximum" << endl;
        cout << "3. Display Heap" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                insert(value);
                cout << "Value inserted successfully!" << endl;
                break;
            case 2:
                if (size >= 0) {
                    cout << "Maximum element removed: "
                         << extractMax() << endl;
                } else {
                    cout << "Heap is empty!" << endl;
                }
                break;
            case 3:
                display();
                break;
            case 4:
                cout << "Program ended." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 4);
    return 0;
}

