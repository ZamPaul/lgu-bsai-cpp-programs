#include<iostream>
using namespace std;

// traversal and search
// insertion => insertAtHead, insertAtPosition, insertAtTail
// deletion
// reversal

// doubly

// data, next pointer(next node), prev pointer(previous node)
struct Node{
    int data;
    Node* next;
    Node* prev;

    Node(int d){
        data = d;
        // pointer -> memory address or nullptr
        next = nullptr;
        prev = nullptr;
    }
};

void insert(Node*& head, Node*& tail, int value){
    Node* newNode = new Node(value);

    // if the linked list is empty, no head, no tail
    // if head equals nullptr
    if(head == nullptr){
        head = newNode;
        tail = newNode;
        return;
    // only one node exist in linked list
    }else if(head == tail){
        tail = newNode;
        head->next = tail;
        tail->prev = head;
        tail->next = nullptr;
    // neither the linked list is empty nor there is only one node
    // insert at the end / after tail
    }else{
        // tail is a seperate pointer pointing to 5th bacha, and the 5th bacha is a memory
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    // list is not empty, find the appropriate position
    // while()

}

void printList(Node*& head){
    Node* current = head;
    while(current != nullptr){
        cout << current->data << "->";
        current = current->next;
    }
    cout << "NULL\n";
}

Node* search(Node*& head, int key){
    Node* current = head;

    while(current != nullptr){
        if(current->data == key){
            return current;
        }

        current = current->next;
    }

    // key not found
    if(current == nullptr){
        cout << "Key not found!\n";
        return nullptr;
    }
}

void reverseList(Node*& head, Node*& tail){
    Node* current = head;
    while(current != nullptr){
        Node* temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    Node* temp = head;
    head = tail;
    tail = temp;
}

int main(){
    // Node* n1 = new Node(10);
    // dynamic memory allocation -> create space or delete 
    // one node, same head, same tail
    Node* head  = new Node(20);
    Node* tail = head;
    // next->nullptr 
    insert(head, tail, 30);
    insert(head, tail, 55);
    insert(head, tail, 67);
    insert(head, tail, 87);
    insert(head, tail, 90);

    cout << "Before reversing: \n";
    printList(head);

    reverseList(head, tail);

    cout << "After reversing: \n";
    printList(head);

    return 0;
}