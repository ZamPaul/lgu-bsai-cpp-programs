#include<iostream>
#include<string>
#include<algorithm>
using namespace std;

void merge(int arr[], int st, int mid, int end){
    // create a new temporary array
    // copy all elements from index left to right in the original array, but in sorted order(how we would sort it is explained below)
    // then copy that sorted array back to the original array in those same index interval 
    
    // for sorting the temporary array:
    // divide the original array slice(from left to right) it in two halves: 
    // left halve: left to mid
    // right halve: mid+1 to right
    // now we have two slices to loop on
    // on each iteration move forward until we reach the end of either the left or right halve  
    // compare the first element of left halve to first element of the right halve
    // if the element on the left halve is smaller, append that to the new array, and move forward in the left halve, 
    // if the one on the right halve is smaller, append that to the new array, and move forward in the right halve,
    // after the loop ends, 
    // check both left and right halve of the array slice for any remaining elements which we did not append and add them as well to the new array
    // now the slice from the original array which we needed sort, is sorted and stored in our new array
    // loop from index left to right in the original array and in that order copy all elements from the new array back to the original array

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
    int arr[8] = {38, 12, 27, 43, 9, 31, 18, 25};

    mergeSort(arr, 0, 8 - 1);

    cout << "Sorted Array: ";

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0; 
}