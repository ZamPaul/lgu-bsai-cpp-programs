#include <iostream>
using namespace std;

void toBinary(int n) {
    if (n == 0) return;
    toBinary(n / 2);
    cout << n % 2;
}

int digitSum(int n) {
    if (n == 0) return 0;
    return n % 10 + digitSum(n / 10);
}

int singleDigit(int n) {
    if (n < 10) return n;
    return singleDigit(digitSum(n));
}

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int search(int arr[], int size, int target, int index = 0) {
    if (index == size) return -1;
    if (arr[index] == target) return index;
    return search(arr, size, target, index + 1);
}

bool isSorted(int arr[], int size, int index = 0) {
    if (index >= size - 1) return true;
    if (arr[index] > arr[index + 1]) return false;
    return isSorted(arr, size, index + 1);
}

int main() {
    int n;

    cout << "Q1 - Enter a decimal number: ";
    cin >> n;
    cout << "Binary: ";
    if (n == 0) cout << 0;
    else toBinary(n);
    cout << endl;

    cout << "\nQ2 - Enter a number: ";
    cin >> n;
    cout << "Single digit result: " << singleDigit(n) << endl;

    int a, b;
    cout << "\nQ3 - Enter two integers: ";
    cin >> a >> b;
    cout << "GCD: " << gcd(a, b) << endl;

    int size;
    cout << "\nQ4 - Enter array size: ";
    cin >> size;
    int arr[100];
    cout << "Enter elements: ";
    for (int i = 0; i < size; i++) cin >> arr[i];
    int target;
    cout << "Enter element to search: ";
    cin >> target;
    cout << "Index: " << search(arr, size, target) << endl;

    cout << "\nQ5 - Array is "
         << (isSorted(arr, size) ? "sorted" : "not sorted")
         << " in ascending order" << endl;

    return 0;
}