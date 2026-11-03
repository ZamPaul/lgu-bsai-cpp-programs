#include<iostream>
#include<string>
#include<algorithm>

using namespace std;

// core operations:
// traversal -> printing
// insertion at a position
// delete from a position

void printArray(int arr[], int n){
    for(int i = 0; i<n; i++){
        cout << arr[i] << ",";
    }
}
// O(n)

// right shift, reverse loop
int insert(int arr[], int n, int pos, int val){
    // right shift every element from n to pos
    // position would be 1 based
    for(int i = n; i>=pos; i--){
        arr[i] = arr[i - 1];
    }

    arr[pos - 1] = val;

    return n + 1;
}

// O(n + n + n) => O(3n)

// left shift, forward loop
int deleteAtPos(int arr[], int n, int pos){
    for(int i = pos-1; i<=n-2; i++){
        arr[i] = arr[i+1];
    }

    return n - 1;
}

int main(){
    int n = 6;
    // forward loop
    // from pos-1 to n-2
    // 3-1 = 2 to 7-2 = 5
    int arr[] = {12, 15, 18, 20, 29, 78};

    printArray(arr, n);

    n = insert(arr, n, 3, 67);

    cout << "\nafter insertion: \n";

    printArray(arr, n);

    n = deleteAtPos(arr, n, 3);

    cout << "\nafter deletion: \n";

    printArray(arr, n);

    return 0;
}

// O(1)