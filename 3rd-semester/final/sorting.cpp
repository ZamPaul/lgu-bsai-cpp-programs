#include<iostream>
#include<string>
#include<algorithm>

using namespace std;

// three main algos:
// bubble sort
// first loop
// indexing would go from 0 to n-1
// second loop
// indexing would go from 0 to n-1-i
// i=2
// 0 to 7-1-2
// 0 to 4

// { 20, 24, 1, 33, 14, 67, 199 }

void printArray(int arr[], int size) {
    cout << "[ ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
};

void bubble_sort(int arr[], int n){
    for(int i = 0; i<n-1; i++){
        for(int j = 0; j<n-1-i; j++){
            if(arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
            }
        }
    }
};

void selectionSort(int arr[], int n){
    for(int i = 0; i<n-1; i++){
        int min = i;

        for(int j = i+1; j<n; j++){
            if(arr[j] < arr[min]){
                min = j;
            }
        }

        swap(arr[i], arr[min]);
    }
}

void insertion_sort(int arr[], int n){
    for(int i=1; i<n; i++){
        int key = arr[i];
        int j = i-1;
        while(j>=0 && arr[j] > key){
            arr[j+1] = arr[j];
            j--; 
        }
        arr[j+1] = key;
    }
};

int main(){
    int n = 6;
    int arr[] = {12,4,5,1,818,9,100};

    printArray(arr, n);

    insertion_sort(arr, n);

    printArray(arr, n);
    
    
    return 0;
}