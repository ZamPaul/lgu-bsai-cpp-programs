#include<iostream>
#include<string>
#include<cctype>
#include<algorithm>
#include<stack>
using namespace std;

void insertion_sort(char arr[], int n){
    for(int i=1; i<n; i++){
        int key = arr[i];
        int j = i - 1;

        while(j>=0 && arr[j] > key){
            arr[j+1] = arr[j];
            j--;
        }

        arr[j+1] = key;
    }
}

void print_array(char arr[], int n){
    for(int i=0; i<n; i++){
        cout << arr[i] << ", ";
    }
}

struct Node{
    int val;
    Node* next;
};

int main(){
    const int n = 4;
    char arr[n] = {'R', 'N', 'A', 'L'};

    cout << "Before sorting: " << endl;
    print_array(arr, n);

    insertion_sort(arr, n);

    cout << endl << "After sorting: " << endl;
    print_array(arr, n);

    // linked list

    Node* head = new Node;
    head->val=20;
    head->next=nullptr;

    Node* sec = new Node;
    sec->val=80;
    sec->next=nullptr;

    head->next=sec;

    Node* thi = new Node;
    thi->val=50;
    thi->next=nullptr;

    sec->next=thi;

    Node* current = head;
    cout << endl;
    while(current != nullptr){
        +
        cout<<current->val<<"->";
        current = current->next;
    }

    return 0;
}