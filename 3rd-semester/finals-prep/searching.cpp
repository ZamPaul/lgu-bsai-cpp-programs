#include<iostream>
#include<string>
using namespace std;

int binary_search(int arr[], int size, int key){
    int low = 0; 
    int high = size - 1;

    while(low<=high){
        int mid = low + (high-low) / 2;
        
        if(arr[mid] == key) return mid;

        if(arr[mid] < key){
            low = mid + 1;
        }else{
            high = mid - 1;
        }
    }

    return -1;
}
// time complexity:
// best case: O(1), avg case: O(logn), worst case: O(logn)

int linear_search(int arr[], int size, int key){
    for(int i=0; i<size; i++){
        if(arr[i] == key){
            return i;
        }
    }

    return -1;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)