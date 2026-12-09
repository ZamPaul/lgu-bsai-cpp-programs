#include<iostream>
#include<string>
using namespace std;

int partition(int arr[], int st, int end){
    int idx = st - 1; 

    for(int j = st; j<=end-1; j++){
        if(arr[j] <= arr[end]){
            swap()
        }
    }
}

void quickSort(int arr[] int st, int end){
    if(st >= end) return;

    int pvIdx = partition(arr, st, end);
    quickSort(arr, st, pvIdx - 1);
    quickSort(arr, pvIdx + 1, end);
}


int main(){
    return 0;
}