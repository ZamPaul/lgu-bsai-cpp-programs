#include<iostream>
#include<algorithm>
#include<string>
using namespace std;

void printArray(int arr[], int size){
    for(int i=0; i<size; i++){
        cout << arr[i] << " ";
    }
    cout << "\n";
};
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

void bubble_sort(int arr[], int size){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
            }
        }
    }
}
// time complexity:
// best case: O(n^2), avg case: O(n^2), worst case: O(n^2)

void selection_sort(int arr[], int size){
    for(int i=0; i<size-1; i++){
        int min = i;
        for(int j=i+1; j<size; j++){
            if(arr[j] < arr[min]){
                min = j;
            }
        }

        swap(arr[min], arr[i]);
    }
};
// time complexity:
// best case: O(n^2), avg case: O(n^2), worst case: O(n^2)

void insertion_sort(int arr[], int size){
    for(int i=1; i<size; i++){
        int key = arr[i];
        int j = i-1;
        
        while(j>=0 && arr[j] > key){
            swap(arr[j+1], arr[j]);
            j--;
        }

        arr[j+1] = key;
    }
}
// time complexity:
// best case: O(n), avg case: O(n^2), worst case: O(n^2)

int main(){
    const int size = 10;
    int arr[size] = {12,1,3,89,76,20,2,100,22,5};

    bubble_sort(arr, size);

    printArray(arr, size);

    return 0;
}