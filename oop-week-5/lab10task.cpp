#include <iostream>
using namespace std;

int main() {
    int size;

    // Step 1: Ask user for array size
    cout << "Enter the size of the array: ";
    cin >> size;

    // Step 2: Create array dynamically
    int *arr = new int[size];

    // Step 3: Take values from user
    cout << "Enter " << size << " values:" << endl;
    for (int i = 0; i < size; i++) {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }

    // Step 4: Display all values
    cout << "\nArray elements: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << endl;

    // Step 5: Find sum of all elements
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    cout << "Sum of all elements: " << sum << endl;

    // Step 6: Delete allocated memory
    delete[] arr;
    cout << "Memory freed successfully." << endl;

    return 0;
}
