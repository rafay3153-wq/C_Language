#include <iostream>
using namespace std;
#define TABLE_SIZE 10
#define CHAIN_SIZE 7
// ================= LINEAR SEARCH =================
int linearSearch(int a[], int item, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (a[i] == item)
            return i;
    }
    return -1;
}
// ================= RECURSIVE LINEAR SEARCH =================
int recursiveLinearSearch(int a[], int item, int size)
{
    if (size <= 0)
        return -1;
    if (a[size - 1] == item)
        return size - 1;
    return recursiveLinearSearch(a, item, size - 1);
}
// ================= ITERATIVE BINARY SEARCH =================
int binarySearch(int a[], int item, int size)
{
    int start = 0;
    int end = size - 1;
    while (start <= end)
    {
        int mid = start + (end - start) / 2;
        if (a[mid] == item)
            return mid;
        else if (item < a[mid])
            end = mid - 1;
        else
            start = mid + 1;
    }
    return -1;
}
// ================= RECURSIVE BINARY SEARCH =================
int recursiveBinarySearch(int a[], int start, int end, int item)
{
    if (start > end)
        return -1;

    int mid = start + (end - start) / 2;
    if (a[mid] == item)
        return mid;
    else if (item < a[mid])
        return recursiveBinarySearch(a, start, mid - 1, item);

    else
        return recursiveBinarySearch(a, mid + 1, end, item);
}
// ================= LINEAR PROBING HASHING =================
int hashTable[TABLE_SIZE];
void initializeHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = -1;
}
void linearProbingInsert(int key)
{
    int hkey = key % TABLE_SIZE;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        int index = (hkey + i) % TABLE_SIZE;
        if (hashTable[index] == -1)
        {
            hashTable[index] = key;
            cout << "Value inserted at index " << index << endl;
            return;
        }
    }
    cout << "Hash table is full. Cannot insert.\n";
}
void linearProbingSearch(int key)
{
    int hkey = key % TABLE_SIZE;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        int index = (hkey + i) % TABLE_SIZE;
        if (hashTable[index] == key)
        {
            cout << "Value found at index " << index << endl;
            return;
        }
        if (hashTable[index] == -1)
            break;
    }
    cout << "Value not found.\n";
}
void displayLinearProbing()
{
    cout << "\nLinear Probing Hash Table:\n";
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << "Index " << i << " : ";
        if (hashTable[i] == -1)
            cout << "EMPTY";
        else
            cout << hashTable[i];
        cout << endl;
    }
}
// ================= CHAINING HASHING =================
struct Node
{
    int data;
    Node* next;
};
Node* chain[CHAIN_SIZE];
void initializeChain()
{
    for (int i = 0; i < CHAIN_SIZE; i++)
        chain[i] = NULL;
}
void chainingInsert(int value)
{
    int key = value % CHAIN_SIZE;
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = NULL;
    if (chain[key] == NULL)
    {
        chain[key] = newNode;
    }
    else
    {
        Node* temp = chain[key];
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    cout << "Value inserted in chain " << key << endl;
}
void displayChaining()
{
    cout << "\nChaining Hash Table:\n";
    for (int i = 0; i < CHAIN_SIZE; i++)
    {
        cout << "Index " << i << " --> ";
        Node* temp = chain[i];
        while (temp != NULL)
        {
            cout << temp->data << " --> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
}
void chainingDelete(int value)
{
    int key = value % CHAIN_SIZE;
    Node* temp = chain[key];
    Node* prev = NULL;
    while (temp != NULL)
    {
        if (temp->data == value)
        {
            if (prev == NULL)
            {
                chain[key] = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
            delete temp;
            cout << "Value deleted successfully.\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    cout << "Value not found.\n";
}
// ================= MAIN FUNCTION =================
int main()
{
    initializeHashTable();
    initializeChain();
    int choice, size, item;
    int a[100];
    do
    {
        cout << "\n========== LAB 13 ==========\n";
        cout << "1. Iterative Linear Search\n";
        cout << "2. Recursive Linear Search\n";
        cout << "3. Iterative Binary Search\n";
        cout << "4. Recursive Binary Search\n";
        cout << "5. Linear Probing Hashing\n";
        cout << "6. Chaining Hashing\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
            // ITERATIVE LINEAR SEARCH
            case 1:
            {
                cout << "Enter array size: ";
                cin >> size;
                cout << "Enter array elements:\n";
                for (int i = 0; i < size; i++)
                    cin >> a[i];
                cout << "Enter value to search: ";
                cin >> item;
                int result = linearSearch(a, item, size);
                if (result != -1)
                    cout << "Value found at index " << result << endl;
                else
                    cout << "Value not found.\n";

                break;
            }
            // RECURSIVE LINEAR SEARCH
            case 2:
            {
                cout << "Enter array size: ";
                cin >> size;
                cout << "Enter array elements:\n";
                for (int i = 0; i < size; i++)
                    cin >> a[i];
                cout << "Enter value to search: ";
                cin >> item;
                int result = recursiveLinearSearch(a, item, size);
                if (result != -1)
                    cout << "Value found at index " << result << endl;
                else
                    cout << "Value not found.\n";
                break;
            }
            // ITERATIVE BINARY SEARCH
            case 3:
            {
                cout << "Enter array size: ";
                cin >> size;
                cout << "Enter SORTED array elements:\n";

                for (int i = 0; i < size; i++)
                    cin >> a[i];
                cout << "Enter value to search: ";
                cin >> item;
                int result = binarySearch(a, item, size);
                if (result != -1)
                    cout << "Value found at index " << result << endl;
                else
                    cout << "Value not found.\n";
                break;
            }
            // RECURSIVE BINARY SEARCH
            case 4:
            {
                cout << "Enter array size: ";
                cin >> size;
                cout << "Enter SORTED array elements:\n";
                for (int i = 0; i < size; i++)
                    cin >> a[i];
                cout << "Enter value to search: ";
                cin >> item;
                int result = recursiveBinarySearch(a, 0, size - 1, item);
                if (result != -1)
                    cout << "Value found at index " << result << endl;
                else
                    cout << "Value not found.\n";
                break;
            }
            // LINEAR PROBING
            case 5:
            {
                int opt, key;
                do
                {
                    cout << "\n--- LINEAR PROBING ---\n";
                    cout << "1. Insert\n";
                    cout << "2. Search\n";
                    cout << "3. Display\n";
                    cout << "4. Back to Main Menu\n";
                    cout << "Enter choice: ";
                    cin >> opt;
                    switch (opt)
                    {
                        case 1:
                            cout << "Enter value: ";
                            cin >> key;
                            linearProbingInsert(key);
                            break;
                        case 2:
                            cout << "Enter value to search: ";
                            cin >> key;
                            linearProbingSearch(key);
                            break;
                        case 3:
                            displayLinearProbing();
                            break;
                    }
                } while (opt != 4);
                break;
            }
            // CHAINING
            // CHAINING
case 6:
{
    int opt, value;

    do
    {
        cout << "\n--- CHAINING ---\n";
        cout << "1. Insert\n";
        cout << "2. Display\n";
        cout << "3. Delete\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> opt;
        switch (opt)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                chainingInsert(value);
                break;
            case 2:
                displayChaining();
                break;
            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                chainingDelete(value);
                break;
            case 4:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (opt != 4);
    break;
}
            case 7:
                cout << "Program terminated.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);
    return 0;
}
