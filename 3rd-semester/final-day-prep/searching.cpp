#include<iostream>
#include<string>


using namespace std;

// linear sort
// binary search

void printArray(int arr[], int size) {
    cout << "[ ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
};

//  {12,4,5,1,818,9,100}
int linear_search(int arr[], int n, int target){
    for(int i = 0; i<n; i++){
        if(arr[i] == target){
            return i;
        }
    }

    return -1;
}

int binary_search(){

}

int main(){
    int n = 6;
    int arr[] = {12,4,5,1,818,9,100};
    int target = 818;

    // printArray(arr, n);

    int pos = linear_search(arr, n, target);
    cout << "Position of target: " << pos+1;
    // printArray(arr, n);
    
    return 0;
}

