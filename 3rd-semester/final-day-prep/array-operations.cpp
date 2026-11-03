#include<iostream>
#include<string>
// #include<algorithms>

using namespace std;

// O(n)
void print(const int arr[], int n) {      // same as const int* arr
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
}

int insertAtPos(int arr[], int n, int pos, int val){
    // right shift -> looping from right to left, from n to pos
    // 6 to 3
    // pos = 3
    for(int i = n; i >= pos; i--){
        arr[i] = arr[i - 1];
    }
 
    arr[pos - 1] = val;

    // n=n+1;

    return n+1;
}

// O(n)
int deleteAtPos(int arr[], int n, int pos){
    // index = 2 to n - 2 = 5
    for(int i = pos - 1; i < n - 1; i++){
        arr[i] = arr[i+1];
    }

    return n - 1;
}

int main(){
    int n = 6;

    // int arr[] = {10,20,34,67,69,100,};
    int arr[] = {10,20,34,67,69,100};

    print(arr, n);

    // position indexing is 1 based
    n = insertAtPos(arr, n, 3, 14);

    cout << "\n";

    print(arr, n);

    n = deleteAtPos(arr, n, 3);

    cout << "\n";

    print(arr, n);

    return 0;
}
