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

void bubble_sort(int arr[], int size){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
            }
        }
    }
}

void selection_sort(int arr[], int size){
    for(int i=0; i<size-1; i++){
        int min = i;
        for(int j=i+1; i<size; j++){
            if(arr[j] < arr[min]){
                min = j;
            }
        }

        swap(arr[min], arr[i]);
    }
};

void insertion_sort(int arr[], int size){
    for(int i=1; i<size; i++){
        int key = arr[i];
        int j = i-1;
        
        while(j>=0 && arr[j] > key){
            // arr[j+1] = arr[j];
            swap(arr[j+1], arr[j]);
            j--;
        }

        arr[j+1] = key;
    }
}

int main(){
    const int size = 10;
    int arr[size] = {12,1,3,89,76,20,2,100,22,5};

    bubble_sort(arr, size);

    printArray(arr, size);

    return 0;
}