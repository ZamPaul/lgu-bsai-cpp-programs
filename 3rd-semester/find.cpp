#include <iostream>
using namespace std;

int main(){
    int arr[10] = {5, 12, 8, 21, 3, 17, 9, 42, 6, 1};
    int size = 10;

    int target = 21;
    int foundAt = -1;

    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            foundAt = i;
            break;
        }
    }

    if(foundAt == -1){
        cout << "Element " << target << " not found in array" << endl;
    }else{
        cout << "Element " << target << " found at index " << foundAt << endl;
    }

    return 0;
}