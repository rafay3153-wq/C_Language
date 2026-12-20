#include <iostream>
using namespace std;
// ================= DISPLAY ARRAY =================
void displayArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
// ================= OPTIMIZED BUBBLE SORT =================
void bubbleSort(int arr[], int size)
{
    int temp;
    bool swapped;
    for (int i = 0; i < size - 1; i++)
    {
        swapped = false;
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (swapped == false)
            break;
    }
}
// ================= SELECTION SORT =================
int findMinIndex(int arr[], int size, int startIndex)
{
    int min = startIndex;
    for (int i = startIndex + 1; i < size; i++)
    {
        if (arr[i] < arr[min])
        {
            min = i;
        }
    }
    return min;
}
void swapElements(int arr[], int i, int j)
{
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}
void selectionSort(int arr[], int size)
{
    int minIndex;
    for (int i = 0; i < size - 1; i++)
    {
        minIndex = findMinIndex(arr, size, i);
        if (minIndex != i)
        {
            swapElements(arr, i, minIndex);
        }
    }
}
// ================= INSERTION SORT =================
void insertionSort(int arr[], int size)
{
    int i, j, key;
    for (i = 1; i < size; i++)
    {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
// ================= MERGE SORT =================
void merge(int arr[], int tempArray[], int first, int mid, int last)
{
    int firstA = first;
    int lastA = mid;
    int firstB = mid + 1;
    int lastB = last;
    int index = first;
    while (firstA <= lastA && firstB <= lastB)
    {
        if (arr[firstA] <= arr[firstB])
        {
            tempArray[index] = arr[firstA];
            firstA++;
        }
        else
        {
            tempArray[index] = arr[firstB];
            firstB++;
        }
        index++;
    }
    while (firstA <= lastA)
    {
        tempArray[index] = arr[firstA];
        firstA++;
        index++;
    }
    while (firstB <= lastB)
    {
        tempArray[index] = arr[firstB];
        firstB++;
        index++;
    }
    for (int i = first; i <= last; i++)
    {
        arr[i] = tempArray[i];
    }
}
void mergeSort(int arr[], int tempArray[], int first, int last)
{
    if (first < last)
    {
        int mid = first + (last - first) / 2;
        mergeSort(arr, tempArray, first, mid);
        mergeSort(arr, tempArray, mid + 1, last);
        merge(arr, tempArray, first, mid, last);
    }
}
// ================= RECURSIVE BUBBLE SORT =================
void recursiveBubbleSort(int arr[], int size)
{
    if (size <= 1)
        return;
    bool swapped = false;
    for (int i = 0; i < size - 1; i++)
    {
        if (arr[i] > arr[i + 1])
        {
            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;
             swapped = true;
        }
    }
    if (swapped == false)
        return;
    recursiveBubbleSort(arr, size - 1);
}
// ================= LINKED LIST =================
struct Node
{
    int data;
    Node* next;
};
Node* head = NULL;
// Create linked list
void createLinkedList(int arr[], int size)
{
    Node* temp;
    Node* newNode;
    for (int i = 0; i < size; i++)
    {
        newNode = new Node;
        newNode->data = arr[i];
        newNode->next = NULL;
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            temp = head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
}
// Display linked list
void displayLinkedList()
{
    Node* temp = head;
    while (temp != NULL)
    {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}
// ================= BUBBLE SORT LINKED LIST =================
void bubbleSortLinkedList()
{
    if (head == NULL)
        return;
    bool swapped;
    Node* temp;
    do
    {
        swapped = false;
        temp = head;
        while (temp->next != NULL)
        {
            if (temp->data > temp->next->data)
            {
                int value = temp->data;
                temp->data = temp->next->data;
                temp->next->data = value;
                swapped = true;
            }
            temp = temp->next;
        }
    } while (swapped);
}
// ================= SELECTION SORT LINKED LIST =================
void selectionSortLinkedList()
{
    Node* current = head;
    Node* minNode;
    Node* temp;
    while (current != NULL)
    {
        minNode = current;
        temp = current->next;
        while (temp != NULL)
        {
            if (temp->data < minNode->data)
            {
                minNode = temp;
            }
            temp = temp->next;
        }
        if (minNode != current)
        {
            int value = current->data;
            current->data = minNode->data;
            minNode->data = value;
        }
        current = current->next;
    }
}
// ================= INSERTION SORT LINKED LIST =================
void insertionSortLinkedList()
{
    Node* sorted = NULL;
    Node* current = head;
    while (current != NULL)
    {
        Node* nextNode = current->next;
        if (sorted == NULL || sorted->data >= current->data)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* temp = sorted;
            while (temp->next != NULL &&
                   temp->next->data < current->data)
            {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = nextNode;
    }
    head = sorted;
}
// ================= FREE LINKED LIST MEMORY =================
void deleteLinkedList()
{
    Node* temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;

        delete temp;
    }
}
// ================= MAIN FUNCTION =================
int main()
{
    int arr[100];
    int original[100];
    int tempArray[100];
    int size, choice;
    cout << "========== LAB 14: SORTING ALGORITHMS ==========\n";
    cout << "Enter array size: ";
    cin >> size;
    if (size <= 0 || size > 100)
    {
        cout << "Invalid array size.\n";
        return 0;
    }
    cout << "Enter array elements:\n";
    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
        original[i] = arr[i];
    }
    // Create linked list using original array
    createLinkedList(original, size);
    do
    {
        cout << "\n========== SORTING MENU ==========\n";
        cout << "1. Bubble Sort (Optimized)\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Merge Sort\n";
        cout << "5. Recursive Bubble Sort\n";
        cout << "6. Bubble Sort on Linked List\n";
        cout << "7. Selection Sort on Linked List\n";
        cout << "8. Insertion Sort on Linked List\n";
        cout << "9. Display Array\n";
        cout << "10. Display Linked List\n";
        cout << "11. Reset Array and Linked List\n";
        cout << "12. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
            case 1:
                bubbleSort(arr, size);
                cout << "Array sorted using Optimized Bubble Sort:\n";
                displayArray(arr, size);
                break;
            case 2:
                selectionSort(arr, size);
                cout << "Array sorted using Selection Sort:\n";
                displayArray(arr, size);
                break;
            case 3:
                insertionSort(arr, size);
                cout << "Array sorted using Insertion Sort:\n";
                displayArray(arr, size);
                break;
            case 4:
                mergeSort(arr, tempArray, 0, size - 1);
                cout << "Array sorted using Merge Sort:\n";
                displayArray(arr, size);
                break;
            case 5:
                recursiveBubbleSort(arr, size);
                cout << "Array sorted using Recursive Bubble Sort:\n";
                displayArray(arr, size);
                break;
            case 6:
                bubbleSortLinkedList();

                cout << "Linked List sorted using Bubble Sort:\n";
                displayLinkedList();
                break;
            case 7:
                selectionSortLinkedList();
                cout << "Linked List sorted using Selection Sort:\n";
                displayLinkedList();
                break;
            case 8:
                insertionSortLinkedList();
                cout << "Linked List sorted using Insertion Sort:\n";
                displayLinkedList();
                break;
            case 9:
                cout << "Current Array:\n";
                displayArray(arr, size);
                break;
            case 10:
                cout << "Current Linked List:\n";
                displayLinkedList();
                break;
            case 11:
                for (int i = 0; i < size; i++)
                {
                    arr[i] = original[i];
                }
                deleteLinkedList();
                createLinkedList(original, size);
                cout << "Array and Linked List reset successfully.\n";
                break;
            case 12:
                cout << "Program terminated.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 12);
    deleteLinkedList();
    return 0;
}