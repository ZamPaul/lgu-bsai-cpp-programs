#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

void push(int& top, int& arr[], int& element){
    int size = sizeof(arr) / sizeof(arr[0]);
    if(top != -1){
        if(top <= size){
            arr[top] = element;
            top++;
        }
    }
}

int main(){
    // int n1 = 3;
    // int n2 = 4;
    // int arr1[n1] = {1,3,6};
    // int arr2[n2] = {24,10,2};

    // int new_size = n1 + n2;
    // int new_arr[new_size];

    // // 1st array
    // for(int i = 0; i<n1; i++){
    //     new_arr[i] = arr1[i];
    // }

    // // 2nd array
    // for(int i = 0; i<n2; i++){
    //     new_arr[i+n1] = arr2[i];
    // }

    // cout << "New Array: " << endl;
    // for(int i = 0; i<new_size; i++){
    //     cout << new_arr[i] << " ";
    // }

    
    int size = 10;
    int arr[size];

    for(int i = 0; i<size-1; i++){
        cout << "Enter a Number: ";
        cin >> arr[i];
    }

    cout << "Array: " << endl;
    for(int i = 0; i<size-1; i++){
        cout << arr[i] << " ";
    }

    int top = 9;
    push(top, arr, 78);

    cout << "Last index: " << arr[9] << endl;

    return 0;
}
