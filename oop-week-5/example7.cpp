#include <iostream>
using namespace std;

int main() {
    int size;
    cout << "Enter array size: ";
    cin >> size;

    int *arr = new int[size];

    for (int i = 0; i < size; i++) {
        cout << "Enter value for arr[" << i << "]: ";
        cin >> arr[i];
    }

    cout << "\nArray elements are:\n";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    delete[] arr;
    return 0;
}
