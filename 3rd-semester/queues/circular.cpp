#include<iostream>
#include<string>
using namespace std;

const int SIZE = 5;
int que[SIZE];
int front = -1, rear = -1;

void printQueue(){
    int curr = front;
    int eStart, eEnd; 
    // print numbers
    while(curr != rear){
        cout << "[" << curr << " : " << que[curr] << "] ";
        curr = (curr + 1) % SIZE;
        eStart = (curr + 1) % SIZE;
    }

    cout << "[" << curr << " : " << que[curr] << "] ";

    // print empty spaces
    while(eStart != front){
        cout << "[" << eStart << " : " << "empty" << "] ";
        eStart = (eStart + 1) % SIZE;
    }

    cout << endl;
}

bool isFull(){
    return (rear + 1) % SIZE == front;
}

bool isEmpty(){
    return front == -1;
}

void enque(int value){
    if(isFull()){
        cout << "Queue is full, cannot add new value.\n";
        return;
    }

    if(isEmpty()){
        front++;
        que[++rear] = value; 
    }else{
        rear = (rear + 1) % SIZE;
        que[rear] = value;
    }

    cout << "Enqueued:" << value << endl;
}

void deque(){
    if(isEmpty()){
        cout << "No value to dequeue, queue is already empty.\n";
        return;
    }

    cout << "Dequeued:" << que[front] << endl;
    front = (front + 1) % SIZE;
}

void peek(){
    if(isEmpty()){
        cout << "No value to print, queue is empty.\n";
        return;
    }

    cout << que[front] << " is at the front of the queue\n";
}

void showIndexes(){
    cout << "Front: " << front << ", Rear: " << rear << endl;
}

int main(){
    enque(8);
    enque(9);
    enque(10);
    printQueue();
    deque();
    printQueue();
    enque(18);
    printQueue();
    enque(15);
    enque(19);
    printQueue();
    showIndexes();
}
