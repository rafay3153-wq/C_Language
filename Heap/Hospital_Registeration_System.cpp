#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
struct Patient {
    int id;
    string name;
    string condition;
    int priority;
};
Patient H[50];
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
    while (i > 0 && H[parent(i)].priority < H[i].priority) {
        swap(H[parent(i)], H[i]);
        i = parent(i);
    }
}
void insert(Patient p) {
    if (size >= 49) {
        cout << "Registration queue is full!" << endl;
        return;
    }
    size++;
    H[size] = p;
    shiftUp(size);
    cout << "Patient registered successfully!" << endl;
}
void shiftDown(int i) {
    int maxIndex = i;
    int l = leftChild(i);
    if (l <= size && H[l].priority > H[maxIndex].priority) {
        maxIndex = l;
    }
    int r = rightChild(i);
    if (r <= size && H[r].priority > H[maxIndex].priority) {
        maxIndex = r;
    }
    if (i != maxIndex) {
        swap(H[i], H[maxIndex]);
        shiftDown(maxIndex);
    }
}
void extractMax() {
    if (size < 0) {
        cout << "No patients in the queue!" << endl;
        return;
    }
    Patient p = H[0];
    cout << "\nPatient Called for Treatment" << endl;
    cout << "Patient ID: " << p.id << endl;
    cout << "Name: " << p.name << endl;
    cout << "Condition: " << p.condition << endl;
    cout << "Priority: " << p.priority << endl;
    H[0] = H[size];
    size--;
    if (size >= 0) {
        shiftDown(0);
    }
}
void display() {
    if (size < 0) {
        cout << "No patients registered!" << endl;
        return;
    }
    cout << "\n===== PATIENT QUEUE =====\n";
    for (int i = 0; i <= size; i++) {
        cout << "\nPatient ID: " << H[i].id;
        cout << "\nName: " << H[i].name;
        cout << "\nCondition: " << H[i].condition;
        cout << "\nPriority: " << H[i].priority << endl;
    }
}
int main() {
    int choice;
    Patient p;
    do {
        cout << "\n===== HOSPITAL REGISTRATION SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Treat Highest Priority Patient\n";
        cout << "3. Display All Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter Patient ID: ";
                cin >> p.id;
                cout << "Enter Patient Name: ";
                cin >> ws;
                getline(cin, p.name);
                cout << "\nSelect Patient Condition:\n";
                cout << "1. Normal\n";
                cout << "2. Moderate\n";
                cout << "3. Serious\n";
                cout << "4. Severe\n";
                cout << "5. Critical\n";
                cout << "Enter condition: ";
                cin >> p.priority;
                if (p.priority < 1 || p.priority > 5) {
                    cout << "Invalid priority!" << endl;
                    break;
                }
                switch (p.priority) {
                    case 1: p.condition = "Normal"; break;
                    case 2: p.condition = "Moderate"; break;
                    case 3: p.condition = "Serious"; break;
                    case 4: p.condition = "Severe"; break;
                    case 5: p.condition = "Critical"; break;
                }
                insert(p);
                break;
            case 2:
                extractMax();
                break;
            case 3:
                display();
                break;
            case 4:
                cout << "Hospital System Closed." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 4);
    return 0;
}

