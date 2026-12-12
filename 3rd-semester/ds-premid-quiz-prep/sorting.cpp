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

int partition(int arr[], int st, int end){
    int idx = st - 1;
    for(int j = st; j<=end-1; j++){
        if(arr[j] <= arr[end]){
            idx++;
            swap(arr[idx], arr[j]);
        }
    }

    idx++;
    swap(arr[idx], arr[end]);

    return idx;
}

void quickSort(int arr[], int st, int end){
    if(st >= end) return;
    int pvIdx = partition(arr, st, end); 
    quickSort(arr, st, pvIdx - 1);
    quickSort(arr, pvIdx + 1, end);
}

void merge(int arr[], int st, int mid, int end){
    int temp[end - st + 1];
    int i = st;
    int j = mid + 1;
    int k = 0;

    // Compare elements and merge them
    while (i <= mid && j <= end) {
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        }else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements from left part
    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    // Copy remaining elements from right part
    while (j <= end) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    // Copy sorted elements back into original array
    k = 0;
    for (int i=st; i<=end; i++) {
        arr[st + k] = temp[k];
        k++;
    }

}

void mergeSort(int arr[], int st, int end){
    if(st >= end) return;

    int mid = st + (end - st) / 2;
    mergeSort(arr, st, mid);
    mergeSort(arr, mid+1, end);
    merge(arr, st, mid, end);
}

int main(){
    const int size = 10;
    int arr[size] = {12,1,3,89,76,20,2,100,22,5};

    bubble_sort(arr, size);

    printArray(arr, size);

    return 0;
}