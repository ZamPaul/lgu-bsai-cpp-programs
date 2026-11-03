#include <iostream>
#include <limits>

using namespace std;

struct Node{
    int data;
    Node* next;
    Node* prev;
};

void printList(Node*& head){
    Node* current = head;
    while(current != nullptr){
        cout << current->data << "->";
        current = current->next;
    }
    cout << "NULL\n";
}

void insertHead(Node*& head, Node*& tail, int value){
    Node* newNode = new Node(value);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
        return;
    }else if(head == tail){
        tail = newNode;
        head->next = tail;
        tail->prev = head;
        tail->next = nullptr;
    }
}

int main(){
    Node* n1  = new Node;
    Node* n2  = new Node;
    Node* n3  = new Node;
    Node* n4  = new Node;

    n1->data = 15;
    n2->data = 25;
    n3->data = 45;
    n4->data = 84;

    n1->prev = nullptr;

    n1->next = n2;
    n2->prev = n1;

    n2->next = n3;
    n3->prev = n2;

    n3->next = n4;
    n4->prev = n3;

    n4->next = nullptr;

    printList(n1);

    return 0;
}