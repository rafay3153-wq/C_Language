#include <iostream>
using namespace std;
// ================
// DISPLAY ARRAY
// ================
void displayArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
// ================
// BUBBLE SORT
// ================
void bubbleSort(int arr[], int size)
{
    int temp;
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
// ================
// MAIN FUNCTION
// ================
int main()
{
    int arr[100];
    int size;
    cout << "Enter number of elements: ";
    cin >> size;
    if (size <= 0 || size > 100)
    {
        cout << "Invalid array size!";
        return 0;
    }
    cout << "Enter " << size << " elements:" << endl;
    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }
    cout << "\nOriginal Array: ";
    displayArray(arr, size);
    bubbleSort(arr, size);
    cout << "\nSorted Array: ";
    displayArray(arr, size);
    return 0;
}
