#include<iostream>
#include<string>
#include<algorithm>
using namespace std;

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

int main(){
    int arr[6] = {12, 12, 1, 40, 35, 30};
    quickSort(arr, 0, 5);

    for(int i=0; i<6; i++){
        cout << arr[i] << " ";
    }

    return 0;
}