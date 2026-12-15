#include<iostream>
#include<stack>
#include<algorithm>
#include<string>
using namespace std;

void push(const int& size, int& top, int stack[], const int val){
    if(top == size){
        cout << "Stack is full\n";
        return;
    }
    top++;
    stack[top] = val;
    cout << val << " pushed to the stack\n";
};
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)
// space complexity: 0(1)

void pop(const int& size, int& top, int stack[]){
    if(top == -1){
        cout << "Stack is underflow\n";
        return;
    }
    cout << "Removing top element " << stack[top] << " from the stack\n";
    top--;
};
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)
// space complexity: 0(1)

int peek(const int& size, int& top, int stack[]){
    if(top == -1){
        return -1;
    }else{
        return stack[top];
    }
};
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)
// space complexity: O(1)

void display(const int& size, int& top, int stack[]){
    if(top == -1){
        cout << "Stack is empty\n";
        return;
    }
    cout << "Stack: ";
    for(int i=0; i<size; i++){
        cout << stack[i] << " ";
    }
    cout << "\n";
};

int main(){
    const int size = 6;
    int stack[size] = {};
    int top = -1;

    push(size, top, stack, 3);
    push(size, top, stack, 65);
    push(size, top, stack, 12);
    push(size, top, stack, 9);
    push(size, top, stack, 10);
    push(size, top, stack, 78);

    pop(size, top, stack);
    pop(size, top, stack);

    display(size, top, stack);

    peek(size, top, stack);

    return 0;
}