#include <iostream>
using namespace std;

// 1. Sum of all elements in the array
int findSum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// 2. Average of all elements in the array
double findAverage(int arr[], int size) {
    if (size == 0) return 0.0; // avoid division by zero
    return (double)findSum(arr, size) / size;
}

// 3. Find the index of a given element (returns -1 if not found)
int findIndex(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// 4. Swap the position of two elements given their indices
void swapElements(int arr[], int size, int index1, int index2) {
    if (index1 < 0 || index1 >= size || index2 < 0 || index2 >= size) {
        cout << "Invalid index for swap." << endl;
        return;
    }
    int temp = arr[index1];
    arr[index1] = arr[index2];
    arr[index2] = temp;
}

// 5. Delete an element at a given index, shifting later elements left.
//    Returns the new size of the array (size - 1) if successful, otherwise the original size.
int deleteElement(int arr[], int size, int index) {
    if (index < 0 || index >= size) {
        cout << "Invalid index for deletion." << endl;
        return size;
    }
    for (int i = index; i < size - 1; i++) {
        arr[i] = arr[i + 1];
    }
    return size - 1;
}

// Helper to print the array
void printArray(int arr[], int size) {
    cout << "[ ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
}

int main() {
    int arr[10] = {5, 12, 8, 21, 3, 17, 9, 42, 6, 1};
    int size = 10;

    cout << "Original array: ";
    printArray(arr, size);

    // 1. Sum
    cout << "\nSum = " << findSum(arr, size) << endl;

    // 2. Average
    cout << "Average = " << findAverage(arr, size) << endl;

    // 3. Find index
    int target = 21;
    int idx = findIndex(arr, size, target);
    if (idx != -1)
        cout << "\nElement " << target << " found at index " << idx << endl;
    else
        cout << "\nElement " << target << " not found in array" << endl;

    // 4. Swap two elements (e.g., index 0 and index 4)
    cout << "\nSwapping elements at index 0 and 4..." << endl;
    swapElements(arr, size, 0, 4);
    printArray(arr, size);

    // 5. Delete an element (e.g., at index 2)
    cout << "\nDeleting element at index 2..." << endl;
    size = deleteElement(arr, size, 2);
    printArray(arr, size);

    return 0;
}