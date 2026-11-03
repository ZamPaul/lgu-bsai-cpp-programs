#include<iostream>
#include<string>
#include<algorithm>

using namespace std;

void print_array(int arr[], int n){
    for(int i=0; i<n; i++){
        cout << arr[i] << ", ";
    }
}


void bubbleSort(){
    int arr[7] = {12,1,3,2,77,44,100};
    int length = sizeof(arr) / sizeof(arr[0]);

    // from 0 to 5
    // from 0 to 7-0-1 = 6
    //  1
    // from 1 to 5
    // from 0 to
    for(int i=0; i<length-1; i++){
        for(int j = 0; j<length-i-1; j++){
            if(arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
            }
        }
    };

    cout << "Sorted Array: ";
    for (int x = 0; x < length; x++) {           // FIXED : arr is not printable directly
        cout << arr[x] << " ";
    }
}

// larger elements right shift
// 1 to n
// reverse from i-1 to 0
void insertion_sort(char arr[], int n){
    {12,34,2,1,98,56,67}
    for(int i=1; i<n; i++){
        int key = arr[i];
        key = 12;

        int j = i - 1;
        j = 1-0 = 0;

        while(j>=0 && arr[j] > key){
            arr[j+1] = arr[j];
            j--;
        }

        j = -1;

        arr[0] = 12;
    }
}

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

int main(){
    int arr[] = {12,34,2,1,98,56,67};
    int n = 7;

    print_array(arr, n);

    selectionSort(arr, n);

    print_array(arr, n);

    return 0;
}