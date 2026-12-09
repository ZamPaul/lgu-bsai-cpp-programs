#include<iostream>
using namespace std;
const int size = 5;
int que[5];
int front = -1;
int rear = -1;

bool isFull(){
    if(rear == size - 1){
        return 1;
    }
    return 0;
}

void enque(int val){
    if(isFull()){
        cout<<"queue is full";
        return;
    }
    if(front == -1){
        front++;
        que[++rear] = val;
        return;
    }
    que[++rear] = val;
}

bool isEmpty(){
    if(front == -1){
        return 1;
    }
    return 0;
}

void deque(){
    if(isEmpty()){
        cout<<"Queue is empty";
        return;
    }
    front++;
}

void peek(){
    if(isEmpty()){
        cout<<"queue is empty";
        return;
    }
    cout<<que[front];
}


int main(){
    enque(8);
    enque(9);
    peek();
    deque();
    peek();
}