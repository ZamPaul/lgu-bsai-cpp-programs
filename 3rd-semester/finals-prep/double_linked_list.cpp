#include<iostream>
#include<string>
#include<algorithm>

using namespace std;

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

// operations:
// traversal
void printList(Node* head){
    Node* current = head;

    while(current != nullptr){
        cout << current->data << "<->";
        current = current->next;
    }

    cout << "NULL\n";
};
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

// search
Node* searchNode(Node* head, int target){
    // check if head is null
    if(head == nullptr){
        cout << "Linked list is empty\n";
        return nullptr;
    }

    // loop through the list using current
    Node* current = head;
    while(current != nullptr && current->data != target){
        current = current->next;
    }

    // if current is null, target is not found
    if(current == nullptr){
        cout << "Target not found in linked list\n";
        return nullptr;
    }

    // target found
    cout << "Target found\n";
    return current;
} 
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

// insertion: insertHead, insertTail, insertAtPos
void insertHead(Node*& head, Node*& tail, int newValue){
    Node* newNode = new Node(newValue);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }else{
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
}
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)

void insertTail(Node*& head, Node*& tail, int newValue){
    Node* newNode = new Node(newValue);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }else{
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
}
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)

void insertAtPos(Node*& head, Node*& tail, int pos, int newValue){
    Node* newNode = new Node(newValue);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
        return;
    }

    Node* current = head;
    int i = 1;
    while(current != nullptr && i<pos){
        current = current->next;
        i++;
    }

    if(current == nullptr){
        cout << "Position out of range\n";
        return;
    }

    newNode->next = current;
    newNode->prev = current->prev;
    
    current->prev->next = newNode;
    current->prev = newNode;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

// deletion
void deleteNode(Node*& head, Node*& tail, int target){
    if(head == nullptr){
        cout << "Linked list is empty\n";
        return;
    }
    
    Node* current = head;
    while(current != nullptr && current->data != target){
        current = current->next;
    }

    if(current == nullptr){
        cout << target << "does not exist in the linked list\n";
        return;
    }

    if(current == head){
        head->next->prev = nullptr;
        head = head->next;
    }else if(current == tail){
        tail->prev->next = nullptr;
        tail = tail->prev;
    }else{
        current->next->prev = current->prev;
        current->prev->next = current->next;
    }

    delete current;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

// reverse
void reverse(Node*& head, Node*& tail){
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
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

int main(){
    // dynamic memory allocation
    // memory is allocated at run time, not at compile
    Node* head = new Node(29);
    Node* tail = head;

    printList(head);
    insertHead(head, tail, 30);
    printList(head);
    insertHead(head, tail, 40);
    printList(head);
    insertHead(head, tail, 50);
    printList(head);

    deleteNode(head, tail, 40);
    printList(head);

    reverse(head, tail);
    printList(head);
    // Node* target = searchNode(head, 900);

    return 0;
}