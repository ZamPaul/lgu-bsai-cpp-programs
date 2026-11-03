#include<iostream>
#include<string>
#include<algorithm>

using namespace std;

// traversal
// printing
// search
// insertion => 
// deletion
// reverse

struct Node{
    int data;
    Node* next;
    Node* prev;

    Node(int d){
        data = d;
        next = nullptr;
        prev = nullptr;
    }
};

void printList(Node*& head){
    Node* current = head;

    while(current != nullptr){
        cout << current->data << "<->";
        current = current->next;
    }

    cout << "NULL\n";
}

Node* searchNode(Node*& head, int key){
    Node* current = head;

    if(current == nullptr){
        cout << "Linked list is empty, nothing to find.\n";
        return nullptr;
    }

    while(current != nullptr){
        if(current->data == key){
            return current;
        }
    }

    if(current == nullptr){
        cout << "Key does not exist in this Noodle\n";
        return nullptr;
    }
}

void insert(Node*& head, Node*& tail, int val){
    Node* newNode = new Node(val);
    
    if(head == nullptr){
        // cout << "Linked list is empty, nothing to find.\n";
        // head does not exist
        // inserting at head
        head = newNode;
    }else if(head == tail){
        // inserting at tail
        tail = newNode;
        head->next = tail;
        tail->prev = head;
        tail->next = nullptr;
    }else{
        // list has more than 1 nodes
        // insert at the end
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode; 
    }
}

int main(){
    // dynamic 
    Node* head = new Node(10);
    Node* tail = head;

    printList(head);  

    return 0;
}