#include <iostream>
using namespace std;

int main(){
    int arr[10] = {5, 12, 8, 21, 3, 17, 9, 42, 6, 1};
    int size = 10;

    int sum = 0;
    double avg;

    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }

    avg = sum/10;

    cout << "Sum = " << sum << endl;
    cout << "Average = " << avg << endl;

    return 0;
}
